//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Function prototypes
void translateToCat(const char *input, char *output);
void translateFromCat(const char *input, char *output);
void displayHelp();

const char* catLanguageDictionary[] = {
    "Meow",  // 0
    "Purr",  // 1
    "Mew",   // 2
    "Hiss",  // 3
    "Yowl",  // 4
};

const char* englishWords[] = {
    "hello",    // 0
    "friend",   // 1
    "cat",      // 2
    "happy",    // 3
    "food",     // 4
};

void translateToCat(const char *input, char *output) {
    char *token;
    char copy[MAX_LENGTH];
    strcpy(copy, input);
    
    token = strtok(copy, " ");
    output[0] = '\0'; // Initialize output string

    while (token != NULL) {
        if (strcmp(token, "hello") == 0) {
            strcat(output, catLanguageDictionary[0]);
        } else if (strcmp(token, "friend") == 0) {
            strcat(output, catLanguageDictionary[1]);
        } else if (strcmp(token, "cat") == 0) {
            strcat(output, catLanguageDictionary[2]);
        } else if (strcmp(token, "happy") == 0) {
            strcat(output, catLanguageDictionary[3]);
        } else if (strcmp(token, "food") == 0) {
            strcat(output, catLanguageDictionary[4]);
        } else {
            strcat(output, token); // Keep unknown words as is
        }
        strcat(output, " "); // Add space between words
        token = strtok(NULL, " ");
    }
}

void translateFromCat(const char *input, char *output) {
    char *token;
    char copy[MAX_LENGTH];
    strcpy(copy, input);
    
    token = strtok(copy, " ");
    output[0] = '\0'; // Initialize output string

    while (token != NULL) {
        if (strcmp(token, catLanguageDictionary[0]) == 0) {
            strcat(output, englishWords[0]);
        } else if (strcmp(token, catLanguageDictionary[1]) == 0) {
            strcat(output, englishWords[1]);
        } else if (strcmp(token, catLanguageDictionary[2]) == 0) {
            strcat(output, englishWords[2]);
        } else if (strcmp(token, catLanguageDictionary[3]) == 0) {
            strcat(output, englishWords[3]);
        } else if (strcmp(token, catLanguageDictionary[4]) == 0) {
            strcat(output, englishWords[4]);
        } else {
            strcat(output, token); // Keep unknown words as is
        }
        strcat(output, " "); // Add space between words
        token = strtok(NULL, " ");
    }
}

void displayHelp() {
    printf("Welcome to the C Cat Language Translator!\n");
    printf("This program can translate English phrases to Cat language and vice versa.\n");
    printf("Commands:\n");
    printf("1. To translate English to Cat, enter 'translate to cat' followed by your phrase.\n");
    printf("2. To translate Cat to English, enter 'translate from cat' followed by your phrase.\n");
    printf("3. To exit, type 'exit'.\n");
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    
    displayHelp();

    while (1) {
        printf("\nEnter your command: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from fgets
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        }

        if (strncmp(input, "translate to cat", 16) == 0) {
            translateToCat(input + 17, output);
            printf("Cat Language: %s\n", output);
        } else if (strncmp(input, "translate from cat", 18) == 0) {
            translateFromCat(input + 19, output);
            printf("English: %s\n", output);
        } else {
            printf("Invalid command. Please try again or type 'exit' to quit.\n");
        }
    }
    
    return 0;
}