//Falcon-180B DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <ctype.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1000
#define MAX_CODE_SIZE 1000

void generate_key(char* key, int key_size) {
    char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int valid_chars_size = strlen(valid_chars);

    for (int i = 0; i < key_size; i++) {
        key[i] = valid_chars[rand() % valid_chars_size];
    }
}

void generate_message(char* message, int message_size) {
    char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int valid_chars_size = strlen(valid_chars);

    for (int i = 0; i < message_size; i++) {
        message[i] = valid_chars[rand() % valid_chars_size];
    }
}

void generate_code(char* key, char* message, char* code) {
    int key_size = strlen(key);
    int message_size = strlen(message);

    for (int i = 0; i < message_size; i++) {
        char c = message[i];
        int k = key[i % key_size];
        int a = (c + k) % 256;
        code[i] = a;
    }
}

void decrypt_code(char* key, char* code, char* message) {
    int key_size = strlen(key);
    int code_size = strlen(code);

    for (int i = 0; i < code_size; i++) {
        char c = code[i];
        int k = key[i % key_size];
        int a = (c - k + 256) % 256;
        message[i] = a;
    }
}

int main() {
    srand(time(NULL));

    char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    char message[MAX_MESSAGE_SIZE];
    generate_message(message, MAX_MESSAGE_SIZE);

    char code[MAX_CODE_SIZE];
    generate_code(key, message, code);

    printf("Key: %s\n", key);
    printf("Message: %s\n", message);
    printf("Code: %s\n", code);

    decrypt_code(key, code, message);

    printf("Decrypted Message: %s\n", message);

    return 0;
}