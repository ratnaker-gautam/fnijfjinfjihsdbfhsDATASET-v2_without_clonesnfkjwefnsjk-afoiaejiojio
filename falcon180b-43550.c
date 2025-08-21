//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_STRING_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_key;

void generate_key(encryption_key *key) {
    char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int key_length = rand() % MAX_KEY_LENGTH + 1;
    key->key_length = key_length;
    for (int i = 0; i < key_length; i++) {
        int random_char_index = rand() % strlen(valid_chars);
        key->key[i] = valid_chars[random_char_index];
    }
}

void encrypt(char *input_string, encryption_key *key) {
    int input_string_length = strlen(input_string);
    char *encrypted_string = (char *)malloc(input_string_length + 1);
    int encrypted_string_length = 0;
    for (int i = 0; i < input_string_length; i++) {
        char input_char = tolower(input_string[i]);
        int key_index = (int)input_char - 97;
        encrypted_string[encrypted_string_length] = key->key[key_index % key->key_length];
        encrypted_string_length++;
    }
    encrypted_string[encrypted_string_length] = '\0';
    printf("Encrypted string: %s\n", encrypted_string);
    free(encrypted_string);
}

void decrypt(char *encrypted_string, encryption_key *key) {
    int encrypted_string_length = strlen(encrypted_string);
    char *decrypted_string = (char *)malloc(encrypted_string_length + 1);
    int decrypted_string_length = 0;
    for (int i = 0; i < encrypted_string_length; i++) {
        int key_index = (int)encrypted_string[i] - 97;
        char decrypted_char = 'a' + key_index % key->key_length;
        decrypted_string[decrypted_string_length] = decrypted_char;
        decrypted_string_length++;
    }
    decrypted_string[decrypted_string_length] = '\0';
    printf("Decrypted string: %s\n", decrypted_string);
    free(decrypted_string);
}

int main() {
    encryption_key key;
    generate_key(&key);
    char input_string[MAX_STRING_LENGTH];
    printf("Enter a string to encrypt: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    encrypt(input_string, &key);
    printf("Enter the encrypted string to decrypt: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    decrypt(input_string, &key);
    return 0;
}