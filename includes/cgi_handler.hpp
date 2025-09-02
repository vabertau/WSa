#ifndef CGI_HANDLER_HPP
#define CGI_HANDLER_HPP

#include <string>
#include <sys/wait.h>

class CGIHandler {
public:
    static std::string executeCGI(const std::string& scriptPath, const std::string& body);
    
private:
    static std::string dirname(const std::string& path); // Ajout de la fonction utilitaire
};

#endif // CGI_HANDLER_HPP
