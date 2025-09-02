/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   socket.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybeaucou <ybeaucou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 10:58:59 by vabertau          #+#    #+#             */
/*   Updated: 2025/08/27 08:45:55 by ybeaucou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/http_response.hpp"
#include "../includes/cgi_handler.hpp"
#include "../includes/http_request.hpp"
#include "../includes/webserv.hpp"

MultiLogger *logger = NULL;
volatile sig_atomic_t stopServer = 0;

#define MAX_EVENTS 1000

// cette fct set le flag O_NONBLOCK sur notre fd (notre socket)
int setNonBlocking(int fd)
{
	int flags;

	flags = fcntl(fd, F_GETFL, 0); // on recupere les flags en binaire. Ex: O_RDONLY correspond a 0001 et O_NONBLOCK a 0100 donc on recup 0101
	if (flags == -1)
		exit(-1);
	// logger->info("Socket configurated as non blocking", "setNonBlocking");
	return (fcntl(fd, F_SETFL, flags | O_NONBLOCK)); // le symbole | est un OU binaire. Cela signifie que l'on ajoute le flag O_NONBLOCK aux flags existants sans supprimer les autres
}

// cette fonction cree le socket avec les parametres AF_INET (IPv4) et le protocole TCP (SOCK_STREAM)
int createSocket()
{
	int listen_sock = socket(AF_INET, SOCK_STREAM, 0); // creation socket sur ipv4 (AF_INET) avec le protocole TCP (SOCK_STREAM)
	if (listen_sock < 0)
	{
		exit(-1);
	}
	std::cout << "-> Socket d'écoute créé" << std::endl;
	return (listen_sock);
}

// initialise la structure,  definit la famille d adresse comme IPv4, accepte des connexions depuis toutes les interfaces reseau, convertit le port definit en PORT dans l'ordre d'octets attendus par le reseau
int initStruct(struct sockaddr_in &server_addr, int port)
{
	memset(&server_addr, 0, sizeof(server_addr)); // initialise la struct a zero pour eviter toute valeur residuelle
	server_addr.sin_family = AF_INET;			  // definit la famille d adresse comme IPv4
	server_addr.sin_addr.s_addr = INADDR_ANY;	  // accepte des connexions depuis toutes les interfaces reseau
	server_addr.sin_port = htons(port);			  // convertit le port definit en PORT dans l'ordre d'octets attendus par le reseau
	return (0);
}

int clientReceiverSocket(int port)
{
	int listen_sock;
	struct sockaddr_in server_addr;													 // pour bind() uniquement : struct qui contiendra les infos d'adresse du serveur (famille, adresse IP, port)
	listen_sock = createSocket();													 // cette fonction cree le socket avec les parametres AF_INET (IPv4) et le protocole TCP (SOCK_STREAM) et écoutant sur toute les adresses locales (INADDR_ANY)
	setNonBlocking(listen_sock);													 // cette fct set le flag O_NONBLOCK sur notre fd (notre socket)
	initStruct(server_addr, port);													 // initialise la structure,  definit la famille d adresse comme IPv4, accepte des connexions depuis toutes les interfaces reseau, convertit le port definit en PORT dans l'ordre d'octets attendus par le reseau
	if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) // associe le socket d'ecoute a l'adresse et au port specifies dans server_addr
		exit(-1);
	std::cout << "-> Socket bindé : famille IPv4, écoute toutes les adresses, port " << port << std::endl;
	if (listen(listen_sock, SOMAXCONN) < 0) // place le socket en mode ecoute pret a recevoir des connexions, SOMAXCONN est une constante du systeme renvoyant le nb max de demandes de connexion (backog) aue le systeme mettra en file d'attente pour un socket en ecoute
		exit(-1);
	std::cout << "-> Socket lancé en mode écoute : il est prêt à recevoir des connexions" << std::endl;
	return (listen_sock);
}

int myEpoll(std::vector<int> &listen_sock, Config config)
{
	int epoll_fd;
	int i;
	struct epoll_event event; // contient un evenement a surveiller. Sert pour paramétrer epoll_ctl.

	i = 0;
	epoll_fd = epoll_create1(0); // cree une instance epoll, 0 pour pas de param
	std::cout << "-> Instance d'epoll créée" << std::endl;
	if (epoll_fd == -1)
		exit(-1);

	while (i < config.getNumberServers())
	{
		memset(&event, 0, sizeof(event));									  // pour effacer d'evntuels bits precedents pouvant corrompre la config
		event.data.fd = listen_sock[i];										  // associe l'evenement au socket d'ecoute
		event.events = EPOLLIN;												  // indique que l'on souhaite etre notifie lorsqu'il y a des donnees a lire donc ici une nouvelle connexion entrante
		if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_sock[i], &event) == -1) // ajoute le socket listen_sock a l'instance d'epoll afin qu'il soit surveille. epoll_cntl() permet d'ajouter, modifier ou retirer des fds a un ensemble gere par epoll
			exit(-1);
		i++;
	}
	std::cout << "-> epoll surveille le socket d'écoute et notifiera lorsqu'un évènement se produira" << std::endl;
	return (epoll_fd);
}

void newClient(int fd, int epoll_fd, struct epoll_event client_event, std::vector<int> &clients)
{
	struct sockaddr_in client_addr;
	socklen_t client_addr_len = sizeof(client_addr); // ✅ Important !

	int client_fd = accept(fd, (struct sockaddr *)&client_addr, &client_addr_len);
	if (client_fd < 0)
	{
		logger->error("Error during accept", "eventLoop");
		return;
	}

	if (setNonBlocking(client_fd) < 0)
	{
		logger->error("Error during setNonBlocking", "eventLoop");
		close(client_fd);
		return;
	}

	memset(&client_event, 0, sizeof(client_event));
	client_event.data.fd = client_fd;
	client_event.events = EPOLLIN;

	if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_event) < 0)
	{
		logger->error("Error during epoll_ctl", "eventLoop");
		close(client_fd);
		return;
	}

	clients.push_back(client_fd);
	logger->info("New client connected", "eventLoop");
}

std::string readHttpRequestFromClient(int client_fd, std::vector<int> &clients)
{
	std::string bufferJoin;
	char buffer[2048]; // AJOUTER BOUCLE POUR REQUETES PLUS LONGUES ? Buffer données client

	while (1)
	{
		int count_read = read(client_fd, buffer, sizeof(buffer) - 1);
		if (count_read > 0)
		{
			bufferJoin.append(buffer, count_read);
			// if (bufferJoin.find("\r\n\r\n") != std::string::npos) // si on a trouve une fin de requete HTTP
			// 	break;
		}
		else if (count_read == 0) // le client ferme la connexion
		{
			logger->info("Client disconnected", "eventLoop");
			close(client_fd);
			clients.erase(std::remove(clients.begin(), clients.end(), client_fd), clients.end()); // algo qui permet de retirer le client_fd du vector
			return "";
		}
		else
		{
			if (errno == EAGAIN) // plus rien a lire pour l instant
				break;
			else // erreur
			{
				logger->info("Erreur", "eventLoop");
				close(client_fd);
				clients.erase(std::remove(clients.begin(), clients.end(), client_fd), clients.end()); // algo qui permet de retirer le client_fd du vector
				return "";
			}
		}
	}

	return bufferJoin;
}

int eventLoop(std::vector<int> &listen_sock, int epoll_fd, Config config)
{
	struct epoll_event events[MAX_EVENTS]; // epoll_wait va stocker ici les evenements = nouvelle connexion ou donnes a lire
	std::vector<int> clients;			   // mappe chaque client_fd (cle) a sont srvID (valeur) pour savoir a quel serveur virtuel appartient le client
	struct epoll_event client_event;	   // contient un evenement a surveiller. Sert pour paramétrer epoll_ctl.
	int count_ev;
	int fd;

	// Initialisation du logger
	logger = new MultiLogger();
	logger->addLogger(new ConsoleLogger());
	logger->addLogger(new FileLogger());

	while (!stopServer)
	{
		count_ev = epoll_wait(epoll_fd, events, MAX_EVENTS, -1); // remplit event et retourne n le nb d evenements
		if (count_ev < 0)
			break;

		for (int i = 0; i < count_ev; ++i)
		{
			fd = events[i].data.fd; // fd renvoie au fd de l evenement (soit un listen_sock pour les nouvelles connexions soit un client fd pour les donne entrantes)

			// ===== 1) Nouvelle connexion ? cad fd est il un listen_sock ? Si oui, srvID sera != -1=====
			int srvID = -1;
			for (int j = 0; j < static_cast<int>(listen_sock.size()); ++j)
			{
				if (fd == listen_sock[j]) // tous les listen_sock sont parcourus pour voir si l evenement concerne le socket d ecoute j, cad une nouvelle connexion destinee a ce serveur
				{
					srvID = j;
					break;
				}
			}

			if (srvID != -1) // si on a un srvID donc une nouvelle connexion pour ce serveur
			{
				newClient(fd, epoll_fd, client_event, clients);
				continue; // on itere sur le for
			}

			// ===== 2) Données d'un client existant =====
			std::vector<int>::iterator it = std::find(clients.begin(), clients.end(), fd); // find cherche dans le vector la valeur
			if (it == clients.end())													   // si le client n est pas trouve
			{
				// inconnu → fermer
				close(fd);
				continue;
			}
			int client_fd = fd; // fd du client : ces sockets ont ete créées avec un accept (listen_sock...), permet de gérér la communication client (lire sa requête, envoyer une réponse). Chaque connexion a son propre fd.

			if (events[i].events & EPOLLIN) // EPOLLIN = prêt à lire 1 comparaison de bits
			{
				std::string bufferJoin = readHttpRequestFromClient(client_fd, clients);
				if (bufferJoin.empty())
					continue;
				// buffer[count_read] = '\0';
				logger->info("Received message from client", "eventLoop");

				// Parser la requête
				HttpRequest request = parseHttpRequest(bufferJoin);

				if (!request.error.empty())
				{
					sendErrorResponse(client_fd, request);
					continue;
				}
				const MyServerConfig *server = getServer(request, config);
				if (!server)
				{
					sendErrorResponse(client_fd, request);
					continue;
				}
				const LocationConfig &loc = getLocation(request.url, *server);
				if (isRedirection(loc, client_fd))
					continue;
				if (isCGIRequest(request))
					executeCGIRequest(client_fd, request, loc, *server);
				else
				{
					// Traitement normal de la requête HTTP
					std::string response = useRequest(request, config);
					sendResponse(client_fd, response);
				}
			}
		}
	}
	// Fermer tous les clients restants
	for (std::vector<int>::const_iterator it = clients.begin(); it != clients.end(); ++it)
		close(*it);
	for (std::vector<int>::const_iterator it = listen_sock.begin(); it != listen_sock.end(); ++it)
		close(*it);
	close(epoll_fd);
	delete logger;
	return 0;
}

int main(int argc, char **argv)
{
	Config config;
	int epoll_fd;
	int i;

	if (argc > 2)
	{
		std::cerr << "Usage: ./webserv [config_file]" << std::endl;
		return 1;
	}

	i = 0;
	signal(SIGINT, handleSigint);
	if (argc == 2)
	{
		if (!initConfig(config, argv[1])) // recupere la config du serveur
			return 1;
	}
	else
	{
		if (!initConfig(config)) // recupere la config du serveur
			return 1;
	}
	std::vector<int> listen_sock; // le vecteur permettant de stocker les fd de sockets d ecoute du serveur
	while (i < config.getNumberServers())
	{
		listen_sock.push_back(clientReceiverSocket(config.getServerPort(i))); // 1. Création et configuration du socket d'écoute
		i++;
	}
	// std::cout << "-> le socket d'ecoute listen_sock est sur le fd " << listen_sock << " " << std::endl;
	epoll_fd = myEpoll(listen_sock, config); // 2. Création de l'instance d'epoll et association de cette instance au socket d'écoute avec le paramètre : on souhaite être notifié lorsqu'il y a des données à lire (EPOLLIN) donc une nouvelle connexion entrante
	// l instance d epoll a ete cree et remplie avec tous les listen sock (tous les serveurs)
	eventLoop(listen_sock, epoll_fd, config);
}

// int main(void)
// {
//     // 1. CREATION ET CONFIGURATION DU SOCKET D'ECOUTE
//     int     listen_sock;
//     struct  sockaddr_in server_addr; // pour bind() : struct qui contiendra les infos d'adresse du serveur (famille, adresse IP, port)

//     listen_sock = createSocket(); // cette fonction cree le socket avec les parametres AF_INET (IPv4) et le protocole TCP (SOCK_STREAM)
//     setNonBlocking(listen_sock); // cette fct set le flag O_NONBLOCK sur notre fd (notre socket)
//     initStruct(server_addr); // initialise la structure,  definit la famille d adresse comme IPv4, accepte des connexions depuis toutes les interfaces reseau, convertit le port definit en PORT dans l'ordre d'octets attendus par le reseau
//     if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) // associe le socket d'ecoute a l'adresse et au port specifies dans server_addr
//         exit (-1);
//     if (listen(listen_sock, SOMAXCONN) < 0) // place le socket en mode ecoute pret a recevoir des connexions, SOMAXCONN est une constante du systeme renvoyant le nb max de demandes de connexion (backog) aue le systeme mettra en file d'attente pour un socket en ecoute
//         exit (-1);

//     // 2. CREATION DE L INSTANCE D EPOLL ET ENREGISTREMENT DU SOCKET D'ECOUTE
//     /* Epoll est un mecanisme de multiplexage d'E/S de Linux qui va servir a surveiller plusieurs fds (sockets, fichiers...)
//     pour detecter des evenements (dispo de donnees a lire, erreurs...)

//     Fonctionnement du multiplexage :

//     1. Enregistrement des descripteurs :
//         On demande au système de surveiller une liste de descripteurs (les sockets du serveur).
//     2. Attente des événements :
//         On utilise une fonction comme epoll_wait() ou select() pour attendre qu'un ou plusieurs descripteurs deviennent "actifs" (par exemple, un socket reçoit des données, ou un socket est prêt à accepter une nouvelle connexion).
//     3. Traitement des événements :
//         Lorsque la fonction de multiplexage retourne, on obtient la liste des descripteurs qui sont prêts. On peut alors traiter ces descripteurs (lire les données reçues, envoyer des réponses, accepter de nouvelles connexions, etc.)
//         sans avoir passé du temps à vérifier des descripteurs inactifs.

//     Concretement le mutliplexage ne bloque pas car :
//         1. On surveille simultanément plusieurs descripteurs de fichiers (sockets, fichiers, etc.)
//         Plutôt que d'attendre bloquant sur une seule opération (comme read()), le multiplexage vérifie quels descripteurs sont prêts à être lus ou écrits.

//         2. Ne pas bloquer inutilement :au lieu d'appeler read() sur un socket et de rester bloqué, le mécanisme de multiplexage informe lorsque ce socket est prêt. Si un socket n'a pas de données, le programme passe à vérifier un autre socket.
//     */
//     int epoll_fd;
//     struct epoll_event  event; // contient un evenement a surveiller

//     epoll_fd = epoll_create1(0); // cree une instance epoll, 0 pour pas de param
//     if (epoll_fd == -1)
//         exit (-1);

//     event.data.fd = listen_sock; // associe l'evenement au socket d'ecoute
//     event.events = EPOLLIN; // indique que l'on souhaite etre notifie lorsqu'il y a des donnees a lire donc ici une nouvelle connexion entrante
//     if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_sock, &event) == -1) // ajoute le socket listen_sock a l'instance d'epoll afin qu'il soit surveille. epoll_cntl() permet d'ajouter, modifier ou retirer des fds a un ensemble gere par epoll
//         exit (-1);
//     return (0);
//     // 3. BOUCLE D'ÉVÈNEMENTS   4. Acceptation d'une nouvelle connexion
//     struct epoll_event events[MAX_EVENTS];
//     int n;
//     int i;
//     int client_fd;
//     struct sockaddr_in  client_addr;
//     struct  epoll_event client_event;
//     socklent_t client_addr_len = sizeof(client_addr);

//     while (true)
//     {
//         n = epoll_wait(epoll_fd, events, MAX_EVENTS, -1); // epoll_wait stocke dans events[MAX_EVENTS] les evenements qui se produisent. -1 pour attente infinie.
//         if (n == -1)
//             break ;

//     while (i < n)
//     {
//         if (events[i].data.fd == listen_sock) // si c'est listen_sock donc une nouvelle connexion
//         {
//             client_fd = accept(listen_sock, (struct sockaddr *)&client_addr, &client_addr_len); // accept() : Accepte la nouvelle connexion sur le socket d’écoute.
// 	// listen_sock est le socket d’écoute.
// 	// le deuxième paramètre est l’adresse du client (convertie en (struct sockaddr *)).
// 	// client_addr_len permet de préciser la taille de la structure.
//         // message d'erreur et continue
//         }
//         if (setNonBlocking(client_fd) == -1) // on met le socket client qu'on vient de créer avec accept en mode non blocking
//         {
//             close(client_fd);
//             continue;
//         }
//         client_event.data.fd = client_fd;
//         client_event.events = EPOLLIN | EPOLLET;
//         i++;
//     }
// }