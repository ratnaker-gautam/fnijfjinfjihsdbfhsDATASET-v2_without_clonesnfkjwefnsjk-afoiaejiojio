//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char key[MAX_SIZE];
    int key_length;
    char message[MAX_SIZE];
    int message_length;
    char ciphertext[MAX_SIZE];
    int ciphertext_length;
} Cipher;

void generate_key(Cipher* cipher) {
    int i;
    for(i=0; i<MAX_SIZE; i++) {
        cipher->key[i] = rand() % 26 + 'a';
    }
    cipher->key_length = MAX_SIZE;
}

void generate_message(Cipher* cipher) {
    int i;
    for(i=0; i<MAX_SIZE; i++) {
        cipher->message[i] = rand() % 26 + 'a';
    }
    cipher->message_length = MAX_SIZE;
}

void generate_ciphertext(Cipher* cipher) {
    int i, j;
    for(i=0, j=0; i<cipher->message_length; i++) {
        if(isalpha(cipher->message[i])) {
            cipher->ciphertext[j] = cipher->key[(int)cipher->message[i] - 97];
            j++;
        } else {
            cipher->ciphertext[j] = cipher->message[i];
            j++;
        }
    }
    cipher->ciphertext_length = j;
}

int main() {
    Cipher cipher;
    generate_key(&cipher);
    generate_message(&cipher);
    generate_ciphertext(&cipher);

    printf("Key: %s\n", cipher.key);
    printf("Message: %s\n", cipher.message);
    printf("Ciphertext: %s\n", cipher.ciphertext);

    return 0;
}