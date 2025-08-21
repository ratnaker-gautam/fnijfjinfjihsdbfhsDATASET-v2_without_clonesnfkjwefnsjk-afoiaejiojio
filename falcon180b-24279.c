//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 100
#define MAX_MESSAGE_SIZE 1000

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s [encrypt|decrypt] [key]\n", argv[0]);
        exit(1);
    }

    char *mode = argv[1];
    char *key = argv[2];

    int key_size = strlen(key);

    if (key_size > MAX_KEY_SIZE) {
        printf("Error: key is too long.\n");
        exit(1);
    }

    char *message = malloc(MAX_MESSAGE_SIZE);
    printf("Enter message: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0';

    if (strcmp(mode, "encrypt") == 0) {
        encrypt(key, message);
    } else if (strcmp(mode, "decrypt") == 0) {
        decrypt(key, message);
    } else {
        printf("Error: invalid mode.\n");
        exit(1);
    }

    printf("Result: %s\n", message);

    free(message);
    return 0;
}

void encrypt(char *key, char *message) {
    int key_index = 0;
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c - 'A' + key_index) % 26 + 'A';
        }
        message[i] = c;
        key_index = (key_index + 1) % strlen(key);
    }
}

void decrypt(char *key, char *message) {
    int key_index = 0;
    for (int i = 0; i < strlen(message); i++) {
        char c = toupper(message[i]);
        if (isalpha(c)) {
            c = (c - 'A' - key_index + 26) % 26 + 'A';
        }
        message[i] = c;
        key_index = (key_index + 1) % strlen(key);
    }
}