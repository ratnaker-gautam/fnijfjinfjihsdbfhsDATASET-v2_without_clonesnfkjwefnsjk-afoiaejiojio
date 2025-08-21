//Falcon2-11B DATASET v1.0 Category: Modern Encryption ; Style: high level of detail
#include <stdio.h>
#include <string.h>

// Function to encrypt a string using a simple shift cipher
void encrypt(char* input, char* output, int shift) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        char temp = input[i];
        if (temp >= 'a' && temp <= 'z') {
            temp = temp - ('a' - 'A');
        } else if (temp >= 'A' && temp <= 'Z') {
            temp = temp - ('A' - 'a');
        } else {
            temp = temp;
        }
        if (temp < 'a') {
            temp += 26;
        }
        output[i] = temp;
    }
}

// Function to decrypt a string using the same shift cipher
void decrypt(char* input, char* output, int shift) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        char temp = input[i];
        if (temp >= 'a' && temp <= 'z') {
            temp = temp + ('a' - 'A');
        } else if (temp >= 'A' && temp <= 'Z') {
            temp = temp + ('A' - 'a');
        } else {
            temp = temp;
        }
        if (temp > 'z') {
            temp -= 26;
        }
        output[i] = temp;
    }
}

// Main function to test the encryption and decryption functions
int main() {
    char input[] = "Hello, World!";
    char output[100];
    int shift = 3;

    // Encrypt the input string
    encrypt(input, output, shift);
    printf("Encrypted: %s\n", output);

    // Decrypt the encrypted string
    decrypt(output, output, shift);
    printf("Decrypted: %s\n", output);

    return 0;
}