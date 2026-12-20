#include "Sender.h"
#include <iostream>

Sender::Sender(const char* IP,const char* KEY, const unsigned short PORT):KEY(KEY), PORT(PORT) {
    WSADATA wsaData;
    const unsigned int IPLenght=stringLenght(IP)+1;
    IPreceiver=new char[IPLenght];
    for (int i=0; i<IPLenght; i++) {
        IPreceiver[i]=IP[i];
    }
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "ERROR: the socket initialization is impossible";
    }
}
void Sender::setIP(const char* IP) {
    int i;
    for (i=0; IP[i]!='\0'; i++) {
        IPreceiver[i]=IP[i];
    }
    IPreceiver[i]='\0';
}
bool Sender::connect() const {

    sockaddr_in receiver{};

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(PORT);

    if (inet_pton(AF_INET, IPreceiver,&receiver.sin_addr) != 1) {return false;}

    int result = ::connect(socketPath,reinterpret_cast<sockaddr*>(&receiver),sizeof(receiver));
    if (result == SOCKET_ERROR) {
        std::cerr << "ERROR: connect().  Winsock CODE: " << WSAGetLastError() << std::endl;
        return false;
    }
    return result != SOCKET_ERROR;
}

Sender::~Sender() {
    delete[] IPreceiver;
    if (socketPath != INVALID_SOCKET) {
        closesocket(socketPath);
    }
    WSACleanup();
}
//TCP
SenderTCP::SenderTCP(const char *IP, const char *KEY, const unsigned short PORT):Sender(IP,KEY, PORT) {
    socketPath = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if (socketPath==INVALID_SOCKET) {
        std::cerr << "ERROR: invalid socket";
    }
}
bool SenderTCP::send(Message message) {
    if (socketPath == INVALID_SOCKET) {
        std::cerr << "ERROR: invalid socket\n";
        return false;
    }
    message.encription(KEY);
    int bytesSent = ::send(socketPath, message.print(), message.getLenght(), 0);
    if (bytesSent == SOCKET_ERROR) {
        std::cerr << "ERROR: can't send. Winsock CODE: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}
