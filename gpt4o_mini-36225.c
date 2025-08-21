//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 256

typedef struct {
    char theory[MAX_LENGTH];
    char source[MAX_LENGTH];
} ConspiracyTheory;

ConspiracyTheory theories[MAX_THEORIES];
int theoryCount = 0;

// Function to load conspiracy theories from a file
void loadTheories(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(theories[theoryCount].theory, MAX_LENGTH, file) != NULL) {
        theories[theoryCount].theory[strcspn(theories[theoryCount].theory, "\n")] = 0; // Remove newline
        strcpy(theories[theoryCount].source, "Unknown");
        theoryCount++;
    }
    
    fclose(file);
}

// Function to generate a random conspiracy theory
void generateRandomTheory() {
    if (theoryCount == 0) {
        printf("No conspiracy theories loaded. Please load some theories.\n");
        return;
    }

    srand(time(NULL));
    int randomIndex = rand() % theoryCount;
    printf("Conspiracy Theory: %s\n", theories[randomIndex].theory);
    printf("Source: %s\n", theories[randomIndex].source);
}

// Function to display instructions
void displayInstructions() {
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Commands:\n");
    printf("1. load <filename> - Load conspiracy theories from a file.\n");
    printf("2. generate - Generate a random conspiracy theory.\n");
    printf("3. exit - Exit the program.\n");
}

// Main function
int main(int argc, char *argv[]) {
    char command[MAX_LENGTH];

    displayInstructions();

    while (1) {
        printf("\nEnter command: ");
        if (fgets(command, MAX_LENGTH, stdin) == NULL) {
            perror("Error reading command");
            continue;
        }

        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strncmp(command, "load ", 5) == 0) {
            loadTheories(command + 5);
            printf("Loaded theories from %s.\n", command + 5);
        } else if (strcmp(command, "generate") == 0) {
            generateRandomTheory();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}