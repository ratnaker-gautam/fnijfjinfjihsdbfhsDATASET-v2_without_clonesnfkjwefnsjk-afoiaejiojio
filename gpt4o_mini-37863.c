//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()"

// Function to create a randomized password
void createPassword(char *password) {
    int i;
    size_t charSetLength = strlen(CHAR_SET);
    for (i = 0; i < PASSWORD_LENGTH - 1; i++) {
        password[i] = CHAR_SET[rand() % charSetLength];
    }
    password[PASSWORD_LENGTH - 1] = '\0'; // null-terminate the string
}

// In fair Verona where we set our scene
void loveStruckCharacters() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity.\n\n");
    
    printf("From ancient grudge break to new mutiny,\n");
    printf("Where civil blood makes civil hands unclean.\n\n");

    printf("From forth the fatal loins of these two foes\n");
    printf("A pair of star-cross'd lovers take their life;\n\n");
}

// Function to display the password with a poetic twist
void displayPassword(char *password) {
    printf("\nBehold! A secret crafted from the stars,\n");
    printf("Its strength hidden like a heart behind bars.\n");
    printf("With whispers of fortune and fate in each letter,\n");
    printf("Your password awaits, oh dear forgetter!\n");
    
    printf("Your Password is: %s\n", password);
}

// The main act of our tragic tale
int main() {
    char password[PASSWORD_LENGTH];
    srand(time(NULL)); // Seed the random number generator

    loveStruckCharacters(); // Introduce our tale

    // Create a password from the depths of our story
    createPassword(password);
    
    // Enthrall the audience with the generated password
    displayPassword(password);

    return 0; // Make an exit while the story ends
}