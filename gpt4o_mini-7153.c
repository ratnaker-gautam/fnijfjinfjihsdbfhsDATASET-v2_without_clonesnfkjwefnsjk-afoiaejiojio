//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256
#define KEY 7

void print_banner() {
    printf(" -------------------------------------------------------\n");
    printf(" |                 Retro Style Encryption                |\n");
    printf(" |           A Simple Caesar Cipher Implementation      |\n");
    printf(" -------------------------------------------------------\n");
}

void encrypt(char *message, int key) {
    for(int i = 0; message[i] != '\0'; i++) {
        if(message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' + key) % 26 + 'a';
        } else if(message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' + key) % 26 + 'A';
        }
    }
}

void decrypt(char *message, int key) {
    for(int i = 0; message[i] != '\0'; i++) {
        if(message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' - key + 26) % 26 + 'a';
        } else if(message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' - key + 26) % 26 + 'A';
        }
    }
}

void get_user_input(char *message) {
    printf("Enter a message to encrypt (max %d characters): ", MAX_LENGTH);
    fgets(message, MAX_LENGTH, stdin);
    
    // Remove trailing newline
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }
}

int main() {
    char message[MAX_LENGTH];
    char choice;
    
    print_banner();

    while(1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Encrypt a message\n");
        printf("2. Decrypt a message\n");
        printf("3. Exit\n");
        printf("Please enter your choice (1-3): ");
        choice = getchar();
        getchar(); // Consume newline after choice
        
        switch(choice) {
            case '1':
                get_user_input(message);
                encrypt(message, KEY);
                printf("Encrypted message: %s\n", message);
                break;

            case '2':
                get_user_input(message);
                decrypt(message, KEY);
                printf("Decrypted message: %s\n", message);
                break;

            case '3':
                printf("Thank you for using the Retro Style Encryption Program!\n");
                return 0;

            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
    }

    return 0;
}