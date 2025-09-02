#include "webserv.hpp"
#include <vector>
#include <string>

std::string normalizePath(const std::string &path)
{
	if (path.empty())
		return "/";

	std::vector<std::string> parts;
	std::string current = "";

	// Parcourir le chemin caractère par caractère
	for (size_t i = 0; i < path.length(); ++i)
	{
		if (path[i] == '/')
		{
			if (!current.empty())
			{
				if (current == "..")
				{
					// Remonter d'un niveau si possible
					if (!parts.empty())
						parts.erase(parts.end() - 1);
				}
				else if (current != ".")
				{
					// Ajouter le composant normal
					parts.push_back(current);
				}
				current = "";
			}
		}
		else
		{
			current += path[i];
		}
	}

	// Traiter le dernier composant
	if (!current.empty())
	{
		if (current == "..")
		{
			if (!parts.empty())
				parts.erase(parts.end() - 1);
		}
		else if (current != ".")
		{
			parts.push_back(current);
		}
	}

	// Reconstruire le chemin
	std::string result = "/";
	for (size_t i = 0; i < parts.size(); ++i)
	{
		result += parts[i];
		if (i != parts.size() - 1)
			result += "/";
	}

	return result;
}

std::string joinPaths(const std::string &a, const std::string &b)
{
	if (a.empty())
		return b;
	if (b.empty())
		return a;

	std::string result = a;

	// Éviter les doubles slashes
	if (!result.empty() && result[result.length() - 1] == '/' && !b.empty() && b[0] == '/')
		result.erase(result.length() - 1);
	else if (!result.empty() && result[result.length() - 1] != '/' && !b.empty() && b[0] != '/')
		result += '/';

	result += b;
	return result;
}

bool fileExists(const std::string &path)
{
	struct stat buffer;
	return (stat(path.c_str(), &buffer) == 0);
}

// Fonction pour vérifier qu'un chemin reste dans les limites autorisées
bool isPathSafe(const std::string &resolvedPath, const std::string &allowedRoot)
{
	std::string normalizedResolved = normalizePath(resolvedPath);
	std::string normalizedRoot = normalizePath(allowedRoot);

	// S'assurer que le chemin normalisé commence par la racine autorisée
	return normalizedResolved.find(normalizedRoot) == 0;
}

std::string getPath(const std::string &urlPath, const MyServerConfig &server, const LocationConfig &location, bool /*isErrorPage*/)
{
	// Normaliser le chemin URL d'entrée pour éviter les traversées
	std::string normalizedUrlPath = normalizePath(urlPath);
	std::string root = server.getRoot();
	std::string locationPath = location.getPath();
	std::string finalPath;

	// Normaliser la racine
	if (!root.empty())
		root = normalizePath(root);
	else
		root = "/";

	// --- Cas 1 : alias défini ---
	if (!location.getAlias().empty())
	{
		std::string alias = normalizePath(location.getAlias());
		std::string normalizedLocationPath = normalizePath(locationPath);

		if (!locationPath.empty() && normalizedUrlPath.find(normalizedLocationPath) == 0)
		{
			std::string remainder = normalizedUrlPath.substr(normalizedLocationPath.length());
			if (remainder.empty() || remainder[0] != '/')
				remainder = "/" + remainder;
			finalPath = joinPaths(alias, remainder);
		}
		else
		{
			finalPath = joinPaths(alias, normalizedUrlPath);
		}
	}
	// --- Cas 2 : pas d'alias → utiliser root + location path ---
	else
	{
		std::string basePath = root;

		if (!locationPath.empty())
		{
			std::string normalizedLocationPath = normalizePath(locationPath);

			if (normalizedUrlPath.find(normalizedLocationPath) == 0)
			{
				// Retirer le préfixe de location du chemin URL
				std::string remainder = normalizedUrlPath.substr(normalizedLocationPath.length());
				if (remainder.empty() || remainder[0] != '/')
					remainder = "/" + remainder;
				basePath = joinPaths(root, locationPath);
				finalPath = joinPaths(basePath, remainder);
			}
			else
			{
				basePath = joinPaths(root, locationPath);
				finalPath = joinPaths(basePath, normalizedUrlPath);
			}
		}
		else
		{
			finalPath = joinPaths(root, normalizedUrlPath);
		}
	}

	// Normaliser le chemin final
	finalPath = normalizePath(finalPath);

	// Vérification de sécurité : s'assurer que le chemin reste dans la racine autorisée
	std::string allowedRoot = location.getAlias().empty() ? root : normalizePath(location.getAlias());
	if (!isPathSafe(finalPath, allowedRoot))
		return allowedRoot;

	// Préserver le slash final si présent dans l'URL originale
	if (!urlPath.empty() && urlPath[urlPath.size() - 1] == '/' &&
	    !finalPath.empty() && finalPath[finalPath.size() - 1] != '/')
		finalPath += "/";

	return "." + finalPath;
}


std::string resolveTryFiles(const std::string &urlPath, const MyServerConfig &server, const LocationConfig &location)
{
	const std::vector<std::string> &tryFiles = location.getTryFiles();
	if (tryFiles.empty())
		return getPath(urlPath, server, location, false);

	// Normaliser le chemin URL d'entrée
	std::string normalizedUrlPath = normalizePath(urlPath);

	for (size_t i = 0; i < tryFiles.size(); ++i)
	{
		std::string tryFile = tryFiles[i];

		// Remplacer toutes les occurrences de $uri par le chemin normalisé
		size_t pos = 0;
		while ((pos = tryFile.find("$uri", pos)) != std::string::npos)
		{
			tryFile.replace(pos, 4, normalizedUrlPath);
			pos += normalizedUrlPath.length();
		}

		// Obtenir le chemin physique pour ce fichier de test
		std::string pathToTest = getPath(tryFile, server, location, false);

		// Vérifier si le fichier existe
		if (fileExists(pathToTest))
			return pathToTest;
	}

	// Aucun fichier trouvé dans try_files, utiliser le chemin par défaut
	return getPath(urlPath, server, location, false);
}