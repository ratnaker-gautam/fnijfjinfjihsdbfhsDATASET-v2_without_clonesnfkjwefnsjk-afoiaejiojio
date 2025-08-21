//Falcon-180B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_PLAIN_TEXT_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_len;
    char plain_text[MAX_PLAIN_TEXT_SIZE];
    int plain_text_len;
    char cipher_text[MAX_PLAIN_TEXT_SIZE];
    int cipher_text_len;
} encryption_context_t;

encryption_context_t context;

/*
 * Function to initialize the encryption context with a key and plain text to be encrypted
 * @param key the encryption key
 * @param key_len the length of the encryption key
 * @param plain_text the plain text to be encrypted
 * @param plain_text_len the length of the plain text
 */
void encryption_init(char* key, int key_len, char* plain_text, int plain_text_len) {
    strncpy(context.key, key, MAX_KEY_SIZE);
    context.key_len = key_len;
    strncpy(context.plain_text, plain_text, MAX_PLAIN_TEXT_SIZE);
    context.plain_text_len = plain_text_len;
    context.cipher_text_len = 0;
}

/*
 * Function to encrypt the plain text using the Caesar cipher
 */
void encryption_encrypt() {
    int i;
    char ch;
    for(i=0; i<context.plain_text_len; i++) {
        ch = context.plain_text[i];
        if(isalpha(ch)) {
            ch = toupper(ch);
            if(isalpha(ch)) {
                ch = ch + context.key[i%context.key_len];
                if(isalpha(ch)) {
                    context.cipher_text[context.cipher_text_len++] = ch;
                }
            }
        }
    }
    context.cipher_text[context.cipher_text_len] = '\0';
}

/*
 * Function to print the encrypted text
 */
void encryption_print_cipher_text() {
    printf("Encrypted Text: %s\n", context.cipher_text);
}

int main() {
    encryption_init("mykey", 4, "Hello World", 11);
    encryption_encrypt();
    encryption_print_cipher_text();
    return 0;
}