//MISTRAL-7B DATASET v1.0 Category: Modern Encryption ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <math.h>

#define MAX_PLAINTEXT_LENGTH 256
#define SEED 1337

void encrypt(char *plaintext, char *output, int length) {
    int i, j;
    char temp;

    for (i = 0; i < length; i++) {
        output[i] = plaintext[i];
        for (j = 0; j < i; j++) {
            output[i] = output[i] ^ output[j];
            temp = output[i];
            output[i] = output[j];
            output[j] = temp;
        }
    }

    output[length] = '\0';
}

int main() {
    char plaintext[MAX_PLAINTEXT_LENGTH];
    char output[MAX_PLAINTEXT_LENGTH];
    int length;

    printf("Welcome to Curious Encryption! Enter a message to encrypt: ");
    fgets(plaintext, MAX_PLAINTEXT_LENGTH, stdin);
    length = strlen(plaintext);
    plaintext[length - 1] = '\0'; // Remove newline character

    srand(time(NULL) + SEED);
    shuffle(plaintext, length);

    printf("Plaintext: %s\n", plaintext);
    encrypt(plaintext, output, length);

    printf("Encrypted message: ");
    for (int i = 0; i < length; i++) {
        printf("%c", output[i]);
    }
    printf("\n");

    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    write(fd, output, length);
    close(fd);

    return 0;
}

void shuffle(char *arr, int length) {
    int i, j, temp;

    for (i = length - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}