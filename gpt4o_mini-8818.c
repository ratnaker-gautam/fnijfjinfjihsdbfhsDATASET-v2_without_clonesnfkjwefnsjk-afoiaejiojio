//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_MESSAGE_LENGTH 200
#define MAX_BUFFER 256

void getGreetingMessage(char *name, char *greetingMessage) {
    sprintf(greetingMessage, "🎉 Welcome to the Happy Greeting Card, %s! 🎉", name);
}

void customizeMessage(char *greetingMessage, char *customMessage) {
    strcat(greetingMessage, "\nHere's a special message for you:");
    strcat(greetingMessage, "\n");
    strcat(greetingMessage, customMessage);
}

void printFinalCard(char *greetingMessage) {
    printf("\n---------------------------------------------------\n");
    printf("%s\n", greetingMessage);
    printf("---------------------------------------------------\n");
}

int main() {
    char name[MAX_NAME_LENGTH];
    char greetingMessage[MAX_MESSAGE_LENGTH];
    char customMessage[MAX_MESSAGE_LENGTH];

    printf("🌟 Welcome to Happy Greeting Card Creator! 🌟\n");
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character from input

    getGreetingMessage(name, greetingMessage);
    
    printf("You can customize your message!\n");
    printf("Please enter your custom message (max 150 characters): ");
    fgets(customMessage, sizeof(customMessage), stdin);
    customMessage[strcspn(customMessage, "\n")] = 0; // Remove newline character from input

    // Limit the custom message to 150 characters
    if (strlen(customMessage) > 150) {
        customMessage[150] = '\0'; // Truncate if necessary
    }

    customizeMessage(greetingMessage, customMessage);
    
    printFinalCard(greetingMessage);
    
    printf("🎈 Thank you for using the Greeting Card Creator! 🎈\n");

    return 0;
}