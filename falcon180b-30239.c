//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()"

char *generate_random_string(int length) {
    char *string = (char *)malloc(length + 1);
    if (string == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    for (int i = 0; i < length; i++) {
        string[i] = CHAR_SET[rand() % strlen(CHAR_SET)];
    }

    string[length] = '\0';
    return string;
}

int main() {
    srand(time(NULL));

    char *message = "Hello, world!";
    printf("Original message: %s\n", message);

    char *key = generate_random_string(20);
    printf("Encryption key: %s\n", key);

    int message_length = strlen(message);
    int key_length = strlen(key);

    char encrypted_message[SIZE];
    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_length];
    }
    encrypted_message[message_length] = '\0';

    printf("Encrypted message: %s\n", encrypted_message);

    char decrypted_message[SIZE];
    for (int i = 0; i < message_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % key_length];
    }
    decrypted_message[message_length] = '\0';

    printf("Decrypted message: %s\n", decrypted_message);

    free(key);

    return 0;
}