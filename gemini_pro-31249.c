//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_FILESIZE 1024

typedef struct {
    char name[32];
    char ip[16];
    int port;
    int key;
} player_t;

typedef struct {
    char filename[32];
    char data[MAX_FILESIZE];
    int size;
} file_t;

int main() {
    // Initialize the players
    player_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player");
        sprintf(players[i].ip, "127.0.0.%d", i + 1);
        players[i].port = 5000 + i;
        players[i].key = rand() % 256;
    }

    // Initialize the file
    file_t file;
    strcpy(file.filename, "test.txt");
    strcpy(file.data, "This is a test file.");
    file.size = strlen(file.data);

    // Encrypt the file
    for (int i = 0; i < file.size; i++) {
        file.data[i] ^= players[0].key;
    }

    // Send the file to the players
    for (int i = 1; i < MAX_PLAYERS; i++) {
        // Send the file to the player
        // ...

        // Receive the encrypted file from the player
        // ...

        // Decrypt the file
        for (int j = 0; j < file.size; j++) {
            file.data[j] ^= players[i].key;
        }
    }

    // Print the decrypted file
    printf("%s\n", file.data);

    return 0;
}