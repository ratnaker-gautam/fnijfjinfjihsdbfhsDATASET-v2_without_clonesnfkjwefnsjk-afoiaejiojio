//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 64
#define MAX_BLOCK_LENGTH 16
#define MAX_ROUNDS 100

// Function to convert a string to uppercase
void strtoupper(char* str) {
    int i;
    for(i=0; str[i]!='\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to generate a random key
void generate_key(char* key) {
    int i, j;
    for(i=0; i<MAX_KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LENGTH-1] = '\0';
}

// Function to encrypt a block of text
void encrypt(char* key, char* input, char* output) {
    int i, j, k, rounds;
    char temp[MAX_BLOCK_LENGTH];
    strcpy(temp, input);
    strtoupper(temp);
    strtoupper(key);
    rounds = rand() % MAX_ROUNDS + 1;
    for(i=0; i<rounds; i++) {
        for(j=0; j<MAX_BLOCK_LENGTH; j++) {
            if(temp[j] == 'X') {
                output[j] = 'X';
            } else {
                k = (int)temp[j] + (int)key[i % MAX_KEY_LENGTH];
                if(k > 'Z') {
                    k = k - 26;
                }
                output[j] = k;
            }
        }
        strcpy(temp, output);
    }
}

// Function to decrypt a block of text
void decrypt(char* key, char* input, char* output) {
    int i, j, k, rounds;
    char temp[MAX_BLOCK_LENGTH];
    strcpy(temp, input);
    strtoupper(temp);
    strtoupper(key);
    rounds = rand() % MAX_ROUNDS + 1;
    for(i=0; i<rounds; i++) {
        for(j=0; j<MAX_BLOCK_LENGTH; j++) {
            if(temp[j] == 'X') {
                output[j] = 'X';
            } else {
                k = (int)temp[j] - (int)key[i % MAX_KEY_LENGTH];
                if(k < 'A') {
                    k = k + 26;
                }
                output[j] = k;
            }
        }
        strcpy(temp, output);
    }
}

// Function to display the encrypted/decrypted text
void display(char* text) {
    int i;
    for(i=0; text[i]!='\0'; i++) {
        printf("%c", text[i]);
    }
}

int main(void) {
    char key[MAX_KEY_LENGTH];
    char input[MAX_BLOCK_LENGTH];
    char output[MAX_BLOCK_LENGTH];
    int i;
    srand(time(NULL));
    generate_key(key);
    printf("Enter a message to encrypt: ");
    scanf("%s", input);
    encrypt(key, input, output);
    printf("\nEncrypted message: ");
    display(output);
    printf("\nEnter the encrypted message to decrypt: ");
    scanf("%s", input);
    decrypt(key, input, output);
    printf("\nDecrypted message: ");
    display(output);
    return 0;
}