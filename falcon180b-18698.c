//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to encrypt a message using Caesar cipher
void caesar_encrypt(char *message, int key) {
    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (char) (((int) message[i] - 65 + key) % 26 + 65);
            } else {
                message[i] = (char) (((int) message[i] - 97 + key) % 26 + 97);
            }
        }
        i++;
    }
}

// Function to decrypt a message using Caesar cipher
void caesar_decrypt(char *message, int key) {
    int i = 0;
    while (message[i]!= '\0') {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = (char) (((int) message[i] - 65 - key + 26) % 26 + 65);
            } else {
                message[i] = (char) (((int) message[i] - 97 - key + 26) % 26 + 97);
            }
        }
        i++;
    }
}

// Function to print a message with a given color
void print_colored(char *message, int color) {
    printf("\033[0;%dm%s\033[0m", color, message);
}

int main() {
    srand(time(NULL));
    int key = rand_int(1, 25); // Generate a random key
    char message[100]; // Store the message
    char encrypted_message[100]; // Store the encrypted message
    char decrypted_message[100]; // Store the decrypted message

    // Prompt the user to enter a message
    printf("Enter a message: ");
    fgets(message, 100, stdin);

    // Encrypt the message using Caesar cipher
    caesar_encrypt(message, key);

    // Print the encrypted message with a green color
    print_colored("Encrypted message:", 32);
    printf("%s\n", encrypted_message);

    // Decrypt the encrypted message using Caesar cipher
    caesar_decrypt(encrypted_message, key);

    // Print the decrypted message with a red color
    print_colored("Decrypted message:", 31);
    printf("%s\n", decrypted_message);

    return 0;
}