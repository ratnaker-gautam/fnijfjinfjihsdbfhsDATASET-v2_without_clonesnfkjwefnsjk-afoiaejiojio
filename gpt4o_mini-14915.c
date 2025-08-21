//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Structure representing a line of dialogue
typedef struct {
    char original[MAX_LENGTH];
    char catTranslation[MAX_LENGTH];
} Line;

// Function to translate to Cat Language
char* translateToCatLanguage(const char* str) {
    static char translated[MAX_LENGTH];
    int j = 0;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            translated[j++] = ' ';
        } else {
            translated[j++] = 'm'; // "Meow" sound for non-space characters
            translated[j++] = 'e';
        }
    }
    
    translated[j] = '\0';
    return translated;
}

// Function that reads lines from the user
void readLines(Line lines[], int *lineCount) {
    printf("Oh, fair user, bestow upon me thy words:\n");
    while (*lineCount < MAX_LINES) {
        printf("Line %d (type 'exit' to finish): ", *lineCount + 1);
        fgets(lines[*lineCount].original, MAX_LENGTH, stdin);
        // Remove newline character
        lines[*lineCount].original[strcspn(lines[*lineCount].original, "\n")] = 0;
        
        if (strcmp(lines[*lineCount].original, "exit") == 0) {
            break;
        }

        strcpy(lines[*lineCount].catTranslation, translateToCatLanguage(lines[*lineCount].original));
        (*lineCount)++;
    }
}

// Function to display the translated lines
void displayTranslations(Line lines[], int lineCount) {
    printf("\nTranslated Lines to Cat Language:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < lineCount; i++) {
        printf("Original: %s\n", lines[i].original);
        printf("Cat Speak: %s\n", lines[i].catTranslation);
        printf("------------------------------------------------\n");
    }
}

int main() {
    Line lines[MAX_LINES];
    int lineCount = 0;

    readLines(lines, &lineCount);
    displayTranslations(lines, lineCount);

    return 0;
}