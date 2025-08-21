//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: protected
#include <stdio.h>
#include <string.h>

#define KEY_LENGTH 16
#define MESSAGE_LENGTH 64

// Function to convert a string to an array of characters
void stringToArray(char *str, char *arr, int length) {
    int i;
    for (i = 0; i < length; i++) {
        arr[i] = str[i];
    }
}

// Function to encrypt a message using the Caesar cipher
void encryptCaesar(char *message, char *key, char *cipher) {
    int i, j, k;
    char temp;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp = cipher[i];
        cipher[i] = message[i];
        message[i] = temp;
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (i + j) % MESSAGE_LENGTH;
            if (cipher[k] >= 'a' && cipher[k] <= 'z') {
                temp = cipher[k];
                cipher[k] = cipher[(temp - 'a') + 'A'];
                cipher[(temp - 'a') + 'A'] = temp;
            } else if (cipher[k] >= 'A' && cipher[k] <= 'Z') {
                temp = cipher[k];
                cipher[k] = cipher[(temp - 'A') + 'a'];
                cipher[(temp - 'A') + 'a'] = temp;
            }
        }
    }
    printf("Encrypted Message: %s\n", cipher);
}

// Function to decrypt a message using the Caesar cipher
void decryptCaesar(char *message, char *key, char *plain) {
    int i, j, k;
    char temp;
    for (i = 0; i < MESSAGE_LENGTH; i++) {
        temp = plain[i];
        plain[i] = message[i];
        message[i] = temp;
        for (j = 0; j < KEY_LENGTH; j++) {
            k = (i - j) % MESSAGE_LENGTH;
            if (plain[k] >= 'a' && plain[k] <= 'z') {
                temp = plain[k];
                plain[k] = plain[(temp - 'a') + 'A'];
                plain[(temp - 'a') + 'A'] = temp;
            } else if (plain[k] >= 'A' && plain[k] <= 'Z') {
                temp = plain[k];
                plain[k] = plain[(temp - 'A') + 'a'];
                plain[(temp - 'A') + 'a'] = temp;
            }
        }
    }
    printf("Decrypted Message: %s\n", plain);
}

int main() {
    char message[MESSAGE_LENGTH] = "Hello World!";
    char key[KEY_LENGTH] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char cipher[MESSAGE_LENGTH];
    char plain[MESSAGE_LENGTH];
    stringToArray(message, cipher, MESSAGE_LENGTH);
    encryptCaesar(cipher, key, cipher);
    decryptCaesar(cipher, key, plain);
    stringToArray(plain, message, MESSAGE_LENGTH);
    printf("Original Message: %s\n", message);
    return 0;
}