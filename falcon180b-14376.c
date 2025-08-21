//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define KEY_LENGTH 16

typedef struct {
    char name[20];
    char key[KEY_LENGTH];
} player_t;

player_t players[MAX_PLAYERS];

void generate_key(char* key) {
    for(int i=0; i<KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[KEY_LENGTH] = '\0';
}

void print_key(char* key) {
    printf("Key: ");
    for(int i=0; i<KEY_LENGTH; i++) {
        printf("%c", key[i]);
    }
    printf("\n");
}

void encrypt(char* message, char* key) {
    for(int i=0; message[i]!= '\0'; i++) {
        if(isalpha(message[i])) {
            message[i] = (char)(((int)message[i] - 'A' + (int)key[i%KEY_LENGTH]) % 26 + 'A');
        }
    }
}

void decrypt(char* message, char* key) {
    for(int i=0; message[i]!= '\0'; i++) {
        if(isalpha(message[i])) {
            message[i] = (char)(((int)message[i] - 'A' - (int)key[i%KEY_LENGTH] + 26) % 26 + 'A');
        }
    }
}

int main() {
    srand(time(NULL));
    for(int i=0; i<MAX_PLAYERS; i++) {
        generate_key(players[i].key);
        printf("Player %d's key:\n", i+1);
        print_key(players[i].key);
    }
    char message[100];
    int sender, receiver;
    while(1) {
        printf("Enter message: ");
        scanf("%s", message);
        printf("Enter sender's number: ");
        scanf("%d", &sender);
        printf("Enter receiver's number: ");
        scanf("%d", &receiver);
        if(sender >= 1 && sender <= MAX_PLAYERS && receiver >= 1 && receiver <= MAX_PLAYERS) {
            encrypt(message, players[sender-1].key);
            printf("Encrypted message: ");
            for(int i=0; message[i]!= '\0'; i++) {
                printf("%c", message[i]);
            }
            printf("\n");
            decrypt(message, players[receiver-1].key);
            printf("Decrypted message: ");
            for(int i=0; message[i]!= '\0'; i++) {
                printf("%c", message[i]);
            }
            printf("\n");
        }
        else {
            printf("Invalid input.\n");
        }
    }
    return 0;
}