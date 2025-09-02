#include "webserv.hpp"

extern volatile sig_atomic_t stopServer;

void handleSigint(int signum)
{
	if (signum == SIGINT)
	{
		std::cout << "\n[INFO] Signal SIGINT reçu (Ctrl+C), arrêt du serveur en cours..." << std::endl;
		stopServer = 1;
	}
}