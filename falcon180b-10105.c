//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_KEY_SIZE 1024
#define MAX_TEXT_SIZE 1000000

char *encrypt(char *key, char *text) {
    int key_size = strlen(key);
    int text_size = strlen(text);
    char *result = malloc(MAX_TEXT_SIZE);
    int i, j, k;

    for (i = 0, j = 0; i < text_size; i++) {
        if (isalpha(text[i])) {
            result[j++] = toupper(text[i]);
        }
    }

    for (i = 0; i < key_size; i++) {
        for (j = 0; j < text_size; j++) {
            if (isalpha(result[j])) {
                k = tolower(result[j]) - tolower(key[i]);
                if (k < 0) {
                    k += 26;
                }
                result[j] = tolower(key[k % key_size]);
            }
        }
    }

    return result;
}

char *decrypt(char *key, char *text) {
    int key_size = strlen(key);
    int text_size = strlen(text);
    char *result = malloc(MAX_TEXT_SIZE);
    int i, j, k;

    for (i = 0, j = 0; i < text_size; i++) {
        if (isalpha(text[i])) {
            result[j++] = toupper(text[i]);
        }
    }

    for (i = 0; i < key_size; i++) {
        for (j = 0; j < text_size; j++) {
            if (isalpha(result[j])) {
                k = tolower(result[j]) - tolower(key[i]);
                if (k < 0) {
                    k += 26;
                }
                result[j] = tolower(key[(k + 26) % key_size]);
            }
        }
    }

    return result;
}

int main() {
    char *key = "abcdefghijklmnopqrstuvwxyz";
    char *text = "The quick brown fox jumps over the lazy dog.";
    char *encrypted_text = encrypt(key, text);
    char *decrypted_text = decrypt(key, encrypted_text);

    printf("Original text: %s\n", text);
    printf("Encrypted text: %s\n", encrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}