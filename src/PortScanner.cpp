#include "../include/PortScanner.h"

#include<iostream>
#include<winsock2.h>
#include<WS2tcpip.h>

PortScanner::PortScanner(){
    WSADATA wsaData;
    if(WSAStartup(MAKEWORD(2,2), &wsaData) != 0){
        std::cout<<"Winsock initialization failed" << std::endl;
    }
}

PortScanner::~PortScanner(){
    WSACleanup();
}

std::string PortScanner::getErrorMessage(int &errorCode){
    switch(errorCode){
        case WSAECONNREFUSED:
            return "Connection Refused (Port Closed)";
        
        case WSAETIMEDOUT:
            return "No reponse, Connection Timeout";
        
        case WSAENETUNREACH:
            return "Network unreachable";
        
        case WSAEHOSTUNREACH:
            return "Target unreachable";

        case WSAEACCES:
            return "Access denied";
        
        default:
            return "unknown Winsock error";
    }
}

bool PortScanner::scanPort(const std::string& ip, int port){
    SOCKET clientsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if(clientsocket == INVALID_SOCKET){
        return false;
    }

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if(InetPton(AF_INET, ip.c_str(), &server.sin_addr) != 1){
        closesocket(clientsocket);
        return false;
    }

    bool isOpen = false;

    if(connect(clientsocket, (sockaddr*)& server, sizeof(server)) == 0){
        isOpen = true;
    }else{
        int error = WSAGetLastError();
        std::cout << "Target: " << ip << std::endl;
        std::cout << "Port: " << port << std::endl;
        std::cout << "Error Code: " << error << std::endl;
        std::cout << "Reason: " << getErrorMessage(error);
    }

    closesocket(clientsocket);
    return isOpen;
}