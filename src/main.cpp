#include "../include/PortScanner.h"
#include <iostream>

int main(){
    PortScanner scanner;
    

    std::cout<<"Winsock successfully initialized!" << std::endl;

    if(scanner.scanPort("127.0.0.1",80)){
        std::cout<<"Port open at 80!";
    }


    return 0;
}