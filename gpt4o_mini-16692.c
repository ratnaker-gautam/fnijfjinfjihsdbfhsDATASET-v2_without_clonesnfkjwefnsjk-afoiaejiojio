//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 256

void surrealEncrypt(char *input, char *output, int key) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        char surreal_char = (input[i] + key + (rand() % 100)) % 256;
        output[i] = surreal_char;
    }
    output[i] = '\0';  // Null-terminate the output string
}

void surrealDecrypt(char *input, char *output, int key) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        // Surreal world, where the keys are hidden behind the laughter of sleepy fish
        char surreal_char = (input[i] - key - (rand() % 100) + 256) % 256;
        output[i] = surreal_char;
    }
    output[i] = '\0';  // Null-terminate the output string
}

void printInstructions() {
    printf("Surreal Cryptography - where reality blends with dreams.\n");
    printf("Enter a string of dreams to be encrypted into the stars:\n");
}

void shapeTheDreams() {
    printf("In the garden of paradoxes, the encrypted dreams take form...\n");
    for (int i = 0; i < 5; i++) {
        printf("Blooming dream #%d: ", i + 1);
        for (int j = 0; j < 10; j++) {
            printf("%c", 'A' + rand() % 26);
        }
        printf("\n");
    }
}

int main() {
    char input[BUFFER_SIZE];
    char encrypted[BUFFER_SIZE];
    char decrypted[BUFFER_SIZE];
    int key;

    srand(time(NULL));
    
    printInstructions();
    fgets(input, BUFFER_SIZE, stdin);
    // Stripping newline character from fgets
    input[strcspn(input, "\n")] = 0;

    // The key – a secret born from the ashes of forgotten whispers...
    key = rand() % 256;

    // Encrypting the dreams
    surrealEncrypt(input, encrypted, key);
    printf("Encrypted Dreams: ");
    for (int i = 0; i < strlen(encrypted); i++) {
        printf("%02X ", (unsigned char)encrypted[i]);
    }
    printf("\n");

    // The surreal journey through the looking-glass to decrypt...
    surrealDecrypt(encrypted, decrypted, key);
    printf("Decrypted Dreams: %s\n", decrypted);

    // A whimsical pause for the imagination to flow...
    shapeTheDreams();
    
    printf("Key used for encryption: %d\n", key);
    
    return 0;
}