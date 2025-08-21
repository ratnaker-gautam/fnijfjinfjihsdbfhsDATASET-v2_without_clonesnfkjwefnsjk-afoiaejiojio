//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 5
#define MAX_SIZE 256

void encrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0' && i < MAX_SIZE; ++i) {
        output[i] = input[i] + KEY;
    }
    output[strlen(input)] = '\0'; // Null terminate the output string
}

void decrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0' && i < MAX_SIZE; ++i) {
        output[i] = input[i] - KEY;
    }
    output[strlen(input)] = '\0'; // Null terminate the output string
}

void get_input(char *buffer, int size) {
    printf("Enter a message: ");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

void print_result(const char *message, const char *result) {
    printf("%s: %s\n", message, result);
}

int main() {
    char original[MAX_SIZE];
    char encrypted[MAX_SIZE];
    char decrypted[MAX_SIZE];

    memset(original, '\0', sizeof(original));
    memset(encrypted, '\0', sizeof(encrypted));
    memset(decrypted, '\0', sizeof(decrypted));

    get_input(original, MAX_SIZE);
    
    encrypt(original, encrypted);
    print_result("Encrypted Message", encrypted);

    decrypt(encrypted, decrypted);
    print_result("Decrypted Message", decrypted);

    return 0;
}