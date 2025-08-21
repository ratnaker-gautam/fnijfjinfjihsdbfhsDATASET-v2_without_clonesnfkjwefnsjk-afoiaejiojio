//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A noble knight named Sir Automaton oversees the kingdom's smart home.
// He requires various functions to maintain order and efficiency.

#define MAX_COMMANDS 10

// Structure to hold a command for the automation system
typedef struct {
    char name[50];
    void (*action)();
} Command;

// Function prototypes for commands
void openDrawbridge();
void closeDrawbridge();
void lightCandles();
void extinguishCandles();
void raiseFlags();
void lowerFlags();
void summonServants();
void dismissServants();
void playLute();
void stopLute();

// Array of commands available in the kingdom
Command commands[MAX_COMMANDS];
int commandCount = 0;

// Main function that runs the automation
int main() {
    printf("Welcome to the Kingdom of Automation!\n\n");

    // Adding commands to the kingdom's automation array
    strcpy(commands[commandCount].name, "Open Drawbridge");
    commands[commandCount].action = openDrawbridge;
    commandCount++;

    strcpy(commands[commandCount].name, "Close Drawbridge");
    commands[commandCount].action = closeDrawbridge;
    commandCount++;
    
    strcpy(commands[commandCount].name, "Light Candles");
    commands[commandCount].action = lightCandles;
    commandCount++;

    strcpy(commands[commandCount].name, "Extinguish Candles");
    commands[commandCount].action = extinguishCandles;
    commandCount++;

    strcpy(commands[commandCount].name, "Raise Flags");
    commands[commandCount].action = raiseFlags;
    commandCount++;

    strcpy(commands[commandCount].name, "Lower Flags");
    commands[commandCount].action = lowerFlags;
    commandCount++;

    strcpy(commands[commandCount].name, "Summon Servants");
    commands[commandCount].action = summonServants;
    commandCount++;

    strcpy(commands[commandCount].name, "Dismiss Servants");
    commands[commandCount].action = dismissServants;
    commandCount++;

    strcpy(commands[commandCount].name, "Play Lute");
    commands[commandCount].action = playLute;
    commandCount++;

    strcpy(commands[commandCount].name, "Stop Lute");
    commands[commandCount].action = stopLute;
    commandCount++;

    // Prince starts issuing commands
    char userInput[50];
    printf("Enter a command to control the smart home (type 'exit' to leave):\n");

    while (1) {
        printf("\nAvailable Commands:\n");
        for (int i = 0; i < commandCount; ++i) {
            printf("- %s\n", commands[i].name);
        }
        
        printf("\nYour Command: ");
        fgets(userInput, sizeof(userInput), stdin);
        userInput[strcspn(userInput, "\n")] = 0; // Remove the newline character
        
        if (strcmp(userInput, "exit") == 0) {
            printf("Goodbye, noble warrior!\n");
            break;
        }
        
        // Process the command
        int commandFound = 0;
        for (int i = 0; i < commandCount; ++i) {
            if (strcmp(userInput, commands[i].name) == 0) {
                commands[i].action();
                commandFound = 1;
                break;
            }
        }

        if (!commandFound) {
            printf("Alas! Thy command is not recognized!\n");
        }
    }

    return 0;
}

// Command implementations
void openDrawbridge() {
    printf("The drawbridge has been opened, allowing safe passage across the moat!\n");
}

void closeDrawbridge() {
    printf("The drawbridge has been closed, protecting the castle from marauders!\n");
}

void lightCandles() {
    printf("The candles are now lit, creating a warm and inviting atmosphere.\n");
}

void extinguishCandles() {
    printf("The candles have been extinguished, plunging the room into darkness.\n");
}

void raiseFlags() {
    printf("The royal flags have been raised high, signaling peace and prosperity!\n");
}

void lowerFlags() {
    printf("The royal flags have been lowered, marking a time of mourning.\n");
}

void summonServants() {
    printf("The servants have been summoned to attend to thy needs!\n");
}

void dismissServants() {
    printf("The servants have been dismissed, returning to their duties.\n");
}

void playLute() {
    printf("The sweet sound of the lute fills the halls of the castle, bringing joy!\n");
}

void stopLute() {
    printf("The lute song has ended, leaving a tranquil silence behind.\n");
}