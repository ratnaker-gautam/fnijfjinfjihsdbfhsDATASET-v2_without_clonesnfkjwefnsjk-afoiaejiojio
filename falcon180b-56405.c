//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: decentralized
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Struct to hold the encryption key
struct Key{
    char key[64];
    int size;
};

//Struct to hold the encrypted message
struct EncryptedMessage{
    char message[1000];
    int size;
};

//Function to encrypt the message
void encrypt(char message[], struct Key key){
    int i,j;
    for(i=0;i<strlen(message);i++){
        message[i] = message[i] + key.key[i%key.size];
    }
}

//Function to decrypt the message
void decrypt(char message[], struct Key key){
    int i,j;
    for(i=0;i<strlen(message);i++){
        message[i] = message[i] - key.key[i%key.size];
    }
}

//Function to generate the key
void generateKey(struct Key* key){
    int i;
    for(i=0;i<64;i++){
        key->key[i] = rand()%26 + 'a';
    }
    key->size = 64;
}

//Function to get the key from user input
void getKey(struct Key* key){
    printf("Enter the encryption key: ");
    scanf("%s", key->key);
    key->size = strlen(key->key);
}

//Function to get the message from user input
void getMessage(char message[], int size){
    printf("Enter the message to encrypt: ");
    scanf("%[^\n]", message);
    message[strcspn(message, "\n")] = '\0';
}

//Function to display the encrypted message
void displayEncryptedMessage(struct EncryptedMessage message){
    printf("Encrypted message: %s\n", message.message);
    printf("Size of encrypted message: %d\n", message.size);
}

//Function to display the decrypted message
void displayDecryptedMessage(struct EncryptedMessage message){
    printf("Decrypted message: %s\n", message.message);
    printf("Size of decrypted message: %d\n", message.size);
}

//Main function
int main(){
    struct Key key;
    generateKey(&key);
    struct EncryptedMessage encryptedMessage;
    char message[1000];
    getMessage(message, 1000);
    encrypt(message, key);
    strcpy(encryptedMessage.message, message);
    encryptedMessage.size = strlen(message);
    displayEncryptedMessage(encryptedMessage);
    decrypt(message, key);
    strcpy(encryptedMessage.message, message);
    encryptedMessage.size = strlen(message);
    displayDecryptedMessage(encryptedMessage);
    return 0;
}