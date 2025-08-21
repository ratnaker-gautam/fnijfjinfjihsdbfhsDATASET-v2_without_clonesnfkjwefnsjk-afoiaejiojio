//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_POEM_LENGTH 50

// Global variables
char name[MAX_NAME_LENGTH];
char poem[MAX_POEM_LENGTH];
int numWords;
int numLines;

// Function prototypes
void getName();
void getPoem();
void printPoem();

int main() {
    // Welcome message
    printf("Welcome to my heart, where love resides.\n");

    // Ask for name
    getName();

    // Ask for poem
    getPoem();

    // Print poem
    printPoem();

    return 0;
}

// Function to get name
void getName() {
    printf("What's your name, my love? ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline
}

// Function to get poem
void getPoem() {
    printf("Share with me your deepest desires, your sweetest fires.\n");
    fgets(poem, MAX_POEM_LENGTH, stdin);
    poem[strcspn(poem, "\n")] = 0; // Remove newline

    // Count number of words
    numWords = strcspn(poem, " ");

    // Count number of lines
    numLines = strcspn(poem, "\n");
}

// Function to print poem
void printPoem() {
    printf("My love, your poem is as beautiful as you are:\n");

    // Print words
    for (int i = 0; i < numWords; i++) {
        printf("%s ", poem[i]);
    }

    // Print lines
    for (int i = 0; i < numLines; i++) {
        printf("\n%s", poem[i + 1]);
    }
}