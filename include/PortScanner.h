#ifndef PORTSCANNER_H
#define PORTSCANNER_H

#include<string>

class PortScanner{
    private:
        std::string getErrorMessage(int &errorCode);

    public:
        PortScanner();
        ~PortScanner();
        bool scanPort(const std::string& ip, int port);
};

#endif
