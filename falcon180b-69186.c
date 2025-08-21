//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_INPUT_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char input[MAX_INPUT_SIZE];
    int input_size;
} Message;

void generate_key(char* key, int key_size) {
    for(int i=0; i<key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt(Message* message) {
    char key[MAX_KEY_SIZE];
    generate_key(key, message->key_size);

    for(int i=0; i<message->input_size; i++) {
        message->input[i] = message->input[i] ^ key[i%message->key_size];
    }
}

void decrypt(Message* message) {
    char key[MAX_KEY_SIZE];
    generate_key(key, message->key_size);

    for(int i=0; i<message->input_size; i++) {
        message->input[i] = message->input[i] ^ key[i%message->key_size];
    }
}

void main() {
    srand(time(NULL));

    Message message;
    message.key_size = rand() % MAX_KEY_SIZE + 1;
    message.input_size = rand() % MAX_INPUT_SIZE + 1;

    char input[MAX_INPUT_SIZE];
    printf("Enter a message (max %d characters): ", MAX_INPUT_SIZE);
    fgets(input, MAX_INPUT_SIZE, stdin);

    strncpy(message.input, input, message.input_size);
    message.input[message.input_size-1] = '\0';

    generate_key(message.key, message.key_size);

    encrypt(&message);

    printf("Encrypted message: %s\n", message.input);

    decrypt(&message);

    printf("Decrypted message: %s\n", message.input);
}