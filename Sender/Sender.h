#ifndef SENDER_LIBRARY_H
#define SENDER_LIBRARY_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include "../Message/Message.h"

class Sender {
protected:
    const unsigned short PORT;
    const char* KEY;
    char* IPreceiver;
    SOCKET socketPath=INVALID_SOCKET;
public:
    Sender(const char* IP,const char* KEY, unsigned short PORT);
    ~Sender();
    void setIP(const char* IP);
    bool connect() const;
    virtual bool send(Message message)=0;
};
class SenderTCP : public Sender {
    public:
    SenderTCP(const char* IP,const char* KEY, unsigned short PORT);
    bool send(Message message) override;
};
class SenderUDP : public Sender {
    public:
    SenderUDP(const char* IP,const char* KEY, unsigned short PORT);
    bool send(Message message) override;
};
#endif // SENDER_LIBRARY_H