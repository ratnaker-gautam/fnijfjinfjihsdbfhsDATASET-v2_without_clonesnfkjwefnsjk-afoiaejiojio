//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD "ilovecoding"

// Function to encrypt the diary entries
void encrypt(char *message) {
    int i, j, k;
    char c, d, e;

    for (i = 0; i < strlen(message); i++) {
        c = message[i];
        d = (c + 13) % 26;
        e = (d + 13) % 26;
        message[i] = e;
    }
}

// Function to decrypt the diary entries
void decrypt(char *message) {
    int i, j, k;
    char c, d, e;

    for (i = 0; i < strlen(message); i++) {
        c = message[i];
        d = (c - 13) % 26;
        e = (d - 13) % 26;
        message[i] = e;
    }
}

int main() {
    char password[9];
    char message[100];

    // Ask the user for the password
    printf("Enter your password: ");
    fgets(password, 9, stdin);

    // Check if the password is correct
    if (strcmp(PASSWORD, password) != 0) {
        printf("Invalid password! Please try again...\n");
        return 1;
    }

    // Ask the user for the diary entry
    printf("What's your secret message? ");
    fgets(message, 100, stdin);

    // Encrypt the message
    encrypt(message);

    // Save the encrypted message to a file
    FILE *file = fopen("diary.txt", "w");
    fprintf(file, "%s", message);
    fclose(file);

    // Ask the user if they want to read the encrypted message
    printf("Do you want to read the encrypted message? (y/n) ");
    char choice;
    scanf("%c", &choice);

    // If the user says yes, decrypt and display the message
    if (choice == 'y') {
        FILE *file = fopen("diary.txt", "r");
        char decrypted[100];
        fgets(decrypted, 100, file);
        decrypt(decrypted);
        printf("Your secret message: %s\n", decrypted);
        fclose(file);
    }

    return 0;
}