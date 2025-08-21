//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_BLOCK_SIZE 64

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
} encryption_key;

void generate_key(encryption_key* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int charset_size = strlen(charset);
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key->key[i] = charset[rand() % charset_size];
    }
    key->key_size = rand() % (MAX_KEY_SIZE - 1) + 1;
}

void encrypt(encryption_key* key, char* input, char* output) {
    int input_size = strlen(input);
    int output_size = input_size + 1;
    output[output_size - 1] = '\0';

    for (int i = 0; i < input_size; i++) {
        char c = tolower(input[i]);
        int index = c - 'a';
        if (index >= 0 && index < 26) {
            output[i] = (char) (((int) c + key->key_size) % 26 + 'a');
        } else {
            output[i] = c;
        }
    }
}

void decrypt(encryption_key* key, char* input, char* output) {
    int input_size = strlen(input);
    int output_size = input_size - 1;

    for (int i = 0; i < input_size; i++) {
        char c = tolower(input[i]);
        int index = c - 'a';
        if (index >= 0 && index < 26) {
            c = (char) ((index - key->key_size + 26) % 26 + 'a');
        }
        output[i] = c;
    }
    output[output_size] = '\0';
}

int main() {
    encryption_key key;
    generate_key(&key);
    printf("Key: %s\n", key.key);

    char input[] = "This is a test message.";
    char output[MAX_BLOCK_SIZE];
    encrypt(&key, input, output);
    printf("Encrypted message: %s\n", output);

    decrypt(&key, output, input);
    printf("Decrypted message: %s\n", input);

    return 0;
}