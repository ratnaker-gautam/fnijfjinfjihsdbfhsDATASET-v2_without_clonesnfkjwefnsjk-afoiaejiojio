//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MSG_LEN 256
#define MAX_NAME_LEN 50
#define MAX_COLOR_LEN 10
#define REPEAT_TIMES 5

void displayCheerfulMessage(const char *name, const char *color) {
    printf("\n🎉🎈 Hooray, %s! You have chosen your theme color: %s 🎈🎉\n", name, color);
    printf("Here's a special message just for you:\n");
    printf("🌟 Stay positive, %s! The world is a better place with you in it! 🌟\n", name);
}

void repeatMessage(const char *buffer, int times) {
    for (int i = 0; i < times; i++) {
        printf("%d: %s\n", i + 1, buffer);
    }
}

void customizeMessage(char *baseMessage, const char *name) {
    char temp[MAX_MSG_LEN];
    snprintf(temp, sizeof(temp), baseMessage, name);
    printf("\nHere's your personalized message: \"%s\"\n", temp);
}

void getUserInput(char *name, char *color) {
    printf("🏷️ Please enter your name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0; // Remove trailing newline

    printf("🌈 What's your favorite color? ");
    fgets(color, MAX_COLOR_LEN, stdin);
    color[strcspn(color, "\n")] = 0; // Remove trailing newline
}

int main() {
    char name[MAX_NAME_LEN];
    char color[MAX_COLOR_LEN];
    char cheerMessage[MAX_MSG_LEN];
    
    printf("🎊 Welcome to the Cheerful Message Generator! 🎊\n");
    
    // Get user input
    getUserInput(name, color);

    // Display cheerful message
    displayCheerfulMessage(name, color);

    // Custom message creation
    snprintf(cheerMessage, sizeof(cheerMessage), "Keep shining like a bright star, %s!", name);
    
    // Customize and display the message
    customizeMessage(cheerMessage, name);

    // Repeat the cheerful message
    printf("\nRepeating your message %d times:\n", REPEAT_TIMES);
    repeatMessage(cheerMessage, REPEAT_TIMES);

    // Additional fun message manipulations
    printf("\n🌟 Extra Fun Customizations 🌟\n");
    for (int i = 0; i < 5; i++) {
        printf("🌈 Custom Message %d: %s!!!\n", i + 1, cheerMessage);
        // Rotate color in a playful way
        if (i % 2 == 0) {
            printf("💜 Power of color %s shining through! 💜\n", color);
        } else {
            printf("💚 Feeling energized by your favorite color %s! 💚\n", color);
        }
    }

    printf("\n🎉 Thank you for participating! Remember, your positivity can light up the world! 🎉\n");
    return 0;
}