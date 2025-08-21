//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: all-encompassing
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 10 // number of characters in the key

// function to encrypt the message
void encrypt(char message[100], char key[N]) {
    int i, j;
    for(i=0; message[i]!='\0'; i++) {
        if(isalpha(message[i])) {
            if(isupper(message[i])) {
                message[i] = ((message[i] + key[j%N] - 65) % 26) + 65;
            }
            else {
                message[i] = ((message[i] + key[j%N] - 97) % 26) + 97;
            }
            j++;
        }
    }
}

// function to decrypt the message
void decrypt(char encrypted_message[100], char key[N]) {
    int i, j;
    for(i=0; encrypted_message[i]!='\0'; i++) {
        if(isalpha(encrypted_message[i])) {
            if(isupper(encrypted_message[i])) {
                encrypted_message[i] = ((encrypted_message[i] - key[j%N] - 65) % 26) + 65;
            }
            else {
                encrypted_message[i] = ((encrypted_message[i] - key[j%N] - 97) % 26) + 97;
            }
            j++;
        }
    }
}

// function to generate a random key
void generate_key(char key[N]) {
    int i;
    for(i=0; i<N; i++) {
        key[i] = rand()%26 + 97;
    }
}

// main function to take input from user, encrypt and decrypt the message
int main() {
    char message[100], encrypted_message[100], key[N];
    int choice;

    // generate a random key
    generate_key(key);

    // take input from user
    printf("Enter the message to be encrypted: ");
    scanf("%s", message);

    // encrypt the message
    encrypt(message, key);
    printf("\nEncrypted message: %s\n", message);

    // decrypt the message
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}