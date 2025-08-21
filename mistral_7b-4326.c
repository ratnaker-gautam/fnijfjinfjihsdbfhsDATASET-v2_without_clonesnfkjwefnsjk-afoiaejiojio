//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define ALIEN_ALPHABET_SIZE 15
#define MAX_MESSAGE_SIZE 100

typedef struct {
    char symbol;
    char translation;
} alien_code;

void create_alien_codebook(alien_code *codebook) {
    for (int i = 0; i < ALIEN_ALPHABET_SIZE; i++) {
        codebook[i].symbol = (char) ('A' + i);
        codebook[i].translation = (char) ('E' + (i % 5));
    }
}

void encode_message(char *message, alien_code *codebook) {
    for (int i = 0; i < strlen(message); i++) {
        for (int j = 0; j < ALIEN_ALPHABET_SIZE; j++) {
            if (message[i] == codebook[j].symbol) {
                message[i] = codebook[j].translation;
                break;
            }
        }
    }
}

void save_encoded_message(char *encoded_message, char *filename) {
    int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write(file_fd, encoded_message, strlen(encoded_message));
    close(file_fd);
}

int main() {
    alien_code codebook[ALIEN_ALPHABET_SIZE];
    create_alien_codebook(codebook);

    char message[MAX_MESSAGE_SIZE];
    printf("Enter your message: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0';

    encode_message(message, codebook);

    char encoded_message[MAX_MESSAGE_SIZE];
    strcpy(encoded_message, message);

    save_encoded_message(encoded_message, "encoded_message.txt");

    printf("Encoded message saved to encoded_message.txt.\n");

    return 0;
}