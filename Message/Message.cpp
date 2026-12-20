//
// Created by Utente on 09/11/2026.
//
#include <iostream>
#include "Message.h"
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
bool generateKEY(unsigned char* KEY) {
    return RAND_bytes(KEY,32);
}
int stringLenght(const unsigned char* stringa) {
    int length=0;
    while (stringa[length]!='\0') {
        length++;
    }
    return length;
}
Message::Message(const unsigned char *message){
    lenght=stringLenght(message)+1;
    this->message=new unsigned char[lenght];
    for (int i=0;message[i]!='\0';i++) {
        this->message[i]=message[i];
    }
    this->message[lenght-1]='\0';
}

Message::Message(const Message &message) {
    lenght=message.getLenght();
    this->message=new unsigned char[lenght];
    const unsigned char* tempArray=message.print();
    for (int i=0;i<lenght;i++) {
        this->message[i]=tempArray[i];
    }
}
Message& Message::operator=(const Message& other) {
    if (this==&other) {
        return *this;
    }
    if (message!=nullptr) {
        delete[] message;
    }
    lenght=other.getLenght();
    message=new unsigned char[lenght];
    const unsigned char* tempArray=other.print();
    for (int i=0;i<lenght;i++) {
        this->message[i]=tempArray[i];
    }
    return *this;
}
Message::~Message() {
    delete[] message;
}
const unsigned char* Message::print() const {
    return message;
}

crpt::Message::Message(const ::Message& message,const unsigned char* KEY) {
    ctx=EVP_CIPHER_CTX_new();
    if (EVP_EncryptInit_ex(ctx,EVP_aes_256_gcm(),nullptr,nullptr,nullptr)!=1) {
        std::cerr<<"ERROR: AES initialization failed";
        return;
    }
    if (EVP_CIPHER_CTX_ctrl(ctx,EVP_CTRL_GCM_SET_IVLEN,12,nullptr)!=1) {
        std::cerr<<"ERROR: IV lenght initialization failed";
        return;
    }
    unsigned char IV[12];
    if (RAND_bytes(IV,12)!=1) {
        std::cerr<<"ERROR: IV generation failed";
        return;
    }
    if (EVP_EncryptInit_ex(ctx,nullptr,nullptr,KEY,IV)!=1) {
        std::cerr<<"ERROR: AES initialization failed";
        return;
    }
    unsigned char tag[16];
    unsigned char ciphertxt[message.getLenght()+16];
    int l=0;
    for (int i=0;i<message.getLenght();i++) {
        ciphertxt[i]=message.print()[i];
    }
    EVP_EncryptUpdate(ctx,ciphertxt,&l,message.print(),getLenght());
    this->message=new unsigned char[l+28];

    for (int i=0;i<l;i++) {
        this->message[i+12]=ciphertxt[i];
    }
/////////////////
///
    for (int i=0;i<16;i++) {
        this->message[i+12+l]=tag[i];
    }
    lenght=message.getLenght()+28;

}
