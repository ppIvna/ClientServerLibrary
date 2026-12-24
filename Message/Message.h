//
// Created by Utente on 09/11/2026.
//

#ifndef CLIENT_MESSAGE_H
#define CLIENT_MESSAGE_H
#include <openssl/types.h>

int stringLenght(const char* stringa);
bool generateKEY(unsigned char*KEY);
class Message {
protected:
    unsigned char* message=nullptr;
    unsigned int lenght;
public:
    Message(const unsigned char* message);
    Message(const Message& message);
    Message()=default;
    Message& operator=(const Message& other);
    ~Message();
    const unsigned char* print() const;
    unsigned int getLenght() const {return lenght;}
};
namespace crpt {
    class Message:public ::Message {
    private:
        EVP_CIPHER_CTX* ctx;
    public:
        Message(const char* message, int lenght);

        Message(const ::Message &message, const unsigned char* KEY);

        ::Message decrypt(const unsigned char *KEY);
        void AddLenghtIntestation();
    };
}

#endif //CLIENT_MESSAGE_H