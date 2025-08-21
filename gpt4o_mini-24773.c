//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a maximum size for our cheerful array.
#define MAX_SIZE 1000

// Function to fill the array with random cheerful messages!
void fillArrayWithMessages(char messages[MAX_SIZE][50], int count) {
    const char *cheerfulMessages[] = {
        "You're doing amazing!",
        "Keep shining bright!",
        "Believe in yourself!",
        "You've got this!",
        "Every day is a new beginning!",
        "Smile, it's a beautiful day!",
        "Stay positive, work hard!",
        "You're one of a kind!",
        "Chase your dreams!",
        "Make today your masterpiece!"
    };

    for (int i = 0; i < count; i++) {
        strcpy(messages[i], cheerfulMessages[rand() % (sizeof(cheerfulMessages) / sizeof(cheerfulMessages[0]))]);
    }
}

// Function to print cheerful messages
void printCheerfulMessages(char messages[MAX_SIZE][50], int count) {
    printf("🎉 Here are your cheerful messages! 🎉\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, messages[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(0));
    
    // Create an array to hold cheerful messages.
    char cheerfulMessages[MAX_SIZE][50];
    
    // Number of messages to generate
    int numMessages = 10;

    // Fill the array with cheerful messages
    fillArrayWithMessages(cheerfulMessages, numMessages);
    
    // Print the cheerful messages
    printCheerfulMessages(cheerfulMessages, numMessages);
    
    // Let's make it interactive and ask the user for more messages!
    char userChoice;
    printf("Would you like to see some more cheerful messages? (y/n): ");
    scanf(" %c", &userChoice);

    while (userChoice == 'y' || userChoice == 'Y') {
        printf("\nGenerating more cheerful messages...\n");
        fillArrayWithMessages(cheerfulMessages, numMessages);
        printCheerfulMessages(cheerfulMessages, numMessages);
        
        printf("Would you like to see some more cheerful messages? (y/n): ");
        scanf(" %c", &userChoice);
    }

    printf("\nThank you for spreading cheer today! 🌟 Have a wonderful day!\n");
    
    return 0;
}