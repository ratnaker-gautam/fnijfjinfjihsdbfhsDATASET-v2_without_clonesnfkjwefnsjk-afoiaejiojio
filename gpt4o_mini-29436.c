//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256
#define OFFSET 7

void surreal_mirror(char *str, char *output, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = str[length - i - 1];
    }
    output[length] = '\0'; // Null-terminate the string
}

void encrypt(char *input, char *output) {
    int length = strlen(input);
    surreal_mirror(input, output, length);

    for (int i = 0; i < length; i++) {
        output[i] += OFFSET; // Apply surreal encryption - shift character
    }
}

void decrypt(char *input, char *output) {
    int length = strlen(input);
    
    for (int i = 0; i < length; i++) {
        input[i] -= OFFSET; // Reverse the surreal encryption - shift back
    }
    
    surreal_mirror(input, output, length); // Mirror back to original
}

void bedtime_story(char *prompt) {
    printf("Once upon a time, in the realm of %s,\n", prompt);
    printf("adventurers ventured through jungles of code, where strange characters danced.\n");
    printf("They discovered the <encryption> encased in attempts to speak in hushed tones.\n");
    printf("Their whispers wrapped around strings like shadows in moonlight.\n\n");
}

void perform_encryption() {
    char input[MAX_SIZE];
    char encrypted[MAX_SIZE];
    char decrypted[MAX_SIZE];

    printf("Enter the surreal string to encrypt (up to %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);
    
    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';

    bedtime_story(input);

    printf("Encrypting...\n");
    encrypt(input, encrypted);
    printf("Encrypted String: %s\n", encrypted);

    printf("Decrypting...\n");
    decrypt(encrypted, decrypted);
    printf("Decrypted String: %s\n", decrypted);
    
    if (strcmp(input, decrypted) == 0) {
        printf("The path through the mist was true. The input and decrypted match!\n");
    } else {
        printf("Something surreal happened in the shadows!\n");
    }
}

int main() {
    perform_encryption();
    return 0;
}