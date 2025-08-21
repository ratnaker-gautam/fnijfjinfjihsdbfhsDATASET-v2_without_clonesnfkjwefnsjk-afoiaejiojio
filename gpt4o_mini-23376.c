//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for(int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to create a cheerful message
void createCheerfulMessage(char *finalMessage) {
    char part1[50], part2[50], part3[50];
    
    printf("Let's create a cheerful message! 🎉\n");
    printf("Enter the first part of your message: ");
    fgets(part1, sizeof(part1), stdin);
    part1[strcspn(part1, "\n")] = 0; // Remove newline character
    
    printf("Enter the second part of your message: ");
    fgets(part2, sizeof(part2), stdin);
    part2[strcspn(part2, "\n")] = 0;
    
    printf("Enter the third part of your message: ");
    fgets(part3, sizeof(part3), stdin);
    part3[strcspn(part3, "\n")] = 0;

    // Concatenate the strings
    snprintf(finalMessage, 150, "%s %s %s", part1, part2, part3);
}

// Function to display the cheerful message
void displayMessage(char *message) {
    printf("\n🎊 Your Cheerful Message: \"%s\" 🎊\n", message);
    printf("Length of your message: %ld characters\n", strlen(message));
    
    // Convert to uppercase and display
    char upperCaseMessage[150];
    strcpy(upperCaseMessage, message);
    toUpperCase(upperCaseMessage);
    printf("Message in Uppercase: \"%s\"\n", upperCaseMessage);

    // Reverse the message and display
    char reverseMessage[150];
    strcpy(reverseMessage, message);
    reverseString(reverseMessage);
    printf("Reversed Message: \"%s\"\n", reverseMessage);
}

int main() {
    printf("🌟 Welcome to the Cheerful Message Creator! 🌟\n\n");

    char finalMessage[150];

    createCheerfulMessage(finalMessage);
    displayMessage(finalMessage);

    printf("\nHope this made you smile! 😄\n");
    
    return 0;
}