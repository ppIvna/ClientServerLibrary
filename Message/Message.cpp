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
    ctx = EVP_CIPHER_CTX_new();
    // Inizializzazione
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(),
                           nullptr, nullptr, nullptr) != 1) {
        return;
                           }
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN,
                            12, nullptr) != 1) {
        return;
                            }
    unsigned char IV[12];
    if (RAND_bytes(IV, 12) != 1) {
        return;
    }
    if (EVP_EncryptInit_ex(ctx, nullptr, nullptr, KEY, IV) != 1) {
        return;
    }
    // Preparazione buffer
    int l = 0;
    int finalLen = 0;

    unsigned char tag[16];
    unsigned char ciphertxt[message.getLenght() + 16];

    // 1. Cifratura
    if (EVP_EncryptUpdate(ctx, ciphertxt, &l,
                          message.print(), message.getLenght()) != 1) {
        return;
                          }
    // 2. Finalizzazione
    if (EVP_EncryptFinal_ex(ctx, ciphertxt + l, &finalLen) != 1) {
        return;
    }
    l += finalLen;
    // 3. Recupero TAG
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG,16, tag) != 1) {
        return;
                            }
    // 4. Creazione pacchetto
    lenght = l + 28;
    this->message = new unsigned char[lenght];
    // IV
    memcpy(this->message, IV, 12);
    // Ciphertext
    memcpy(this->message + 12, ciphertxt, l);
    memcpy(this->message + 12 + l, tag, 16);
}
::Message crpt::Message::decrypt(const unsigned char* KEY) {
    const ::Message ERROR((unsigned char*)"DECRYPTION ERROR");
    unsigned char IV[12];
    unsigned char tag[16];
    int ciphertextLen = lenght - 28;
    unsigned char* ciphertext = message + 12;
    // Estrazione IV
    memcpy(IV, message, 12);
    // Estrazione TAG
    memcpy(tag, message + 12 + ciphertextLen, 16);
    ctx = EVP_CIPHER_CTX_new();
    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(),
                           nullptr, nullptr, nullptr) != 1) {
        return ERROR;
                           }
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN,
                            12, nullptr) != 1) {
        return ERROR;
                            }
    if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, KEY, IV) != 1) {
        return ERROR;
    }
    int l = 0;
    int finalLen = 0;

    unsigned char* plaintext= new unsigned char[ciphertextLen + 16];

    if (EVP_DecryptUpdate(
        ctx,
        plaintext,
        &l,
        ciphertext,
        ciphertextLen
    ) != 1) {
        return ERROR;
    }
    if (EVP_CIPHER_CTX_ctrl(
        ctx,
        EVP_CTRL_GCM_SET_TAG,
        16,
        tag
    ) != 1) {
            return ERROR;
    }
    if (EVP_DecryptFinal_ex(
        ctx,
        plaintext + l,
        &finalLen
        ) != 1) {
        std::cerr << "ERROR: Authentication failed";
        return ERROR;
    }
    l += finalLen;
    ::Message ReturnValue(plaintext);
    delete[] plaintext;
    return ReturnValue;
}