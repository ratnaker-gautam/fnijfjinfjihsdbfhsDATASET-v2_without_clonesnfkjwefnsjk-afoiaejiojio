//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a thank you message
void thankYouMessage() {
    printf("Thank you for choosing this encryption program!\n");
    printf("Let's secure your message together with a creative touch!\n\n");
}

// Function to encrypt a message using Caesar cipher
void encryptMessage(char* message, int shift) {
    for (int i = 0; message[i] != '\0'; i++) {
        char ch = message[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = ((ch - 'a' + shift) % 26) + 'a';
        } else if (ch >= 'A' && ch <= 'Z') {
            ch = ((ch - 'A' + shift) % 26) + 'A';
        }
        message[i] = ch;
    }
}

// Function to decrypt a message using Caesar cipher
void decryptMessage(char* message, int shift) {
    encryptMessage(message, 26 - shift); // Decrypting is just encrypting with the inverse shift
}

// Function to request user input and handle it with care
void requestInput(char* buffer, int size, const char* prompt) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    thankYouMessage();

    char message[256];
    int shift;

    requestInput(message, sizeof(message), "Please enter the message you want to encrypt: ");
    requestInput(message, sizeof(message), "Now, please provide the shift value (1-25): ");
    
    // Convert the shift input to an integer
    shift = atoi(message);
    if (shift < 1 || shift > 25) {
        printf("The shift value should be between 1 and 25. Exiting...\n");
        return 1;
    }

    // Encrypting the message
    char originalMessage[256];
    strcpy(originalMessage, message);
    encryptMessage(originalMessage, shift);

    printf("Your encrypted message is: %s\n", originalMessage);

    // Asking for decryption
    char choice[10];
    requestInput(choice, sizeof(choice), "Do you want to decrypt the message? (yes/no): ");
    
    if (strcasecmp(choice, "yes") == 0) {
        decryptMessage(originalMessage, shift);
        printf("The decrypted message is: %s\n", originalMessage);
    } else {
        printf("Thank you for using our program. Your encrypted message is safe and secure!\n");
    }

    return 0;
}