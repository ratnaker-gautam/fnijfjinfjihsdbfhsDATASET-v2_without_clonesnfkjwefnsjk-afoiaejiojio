//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80
#define MAX_INPUT_LENGTH 80

// Struct to hold fortunes
typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

// Function to initialize fortunes array with default values
void initFortunes(Fortune fortunes[]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        strcpy(fortunes[i].text, "Your future is uncertain. ");
    }
}

// Function to add a new fortune to the array
void addFortune(Fortune fortunes[], char* newFortune) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        if (strcmp(fortunes[i].text, "Your future is uncertain. ") == 0) {
            strcpy(fortunes[i].text, newFortune);
            return;
        }
    }
}

// Function to print a random fortune from the array
void printFortune(Fortune fortunes[]) {
    int randIndex = rand() % MAX_FORTUNES;
    printf("%s\n", fortunes[randIndex].text);
}

// Function to get user input and return as a string
char* getInput(char input[]) {
    printf("Enter your question: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    return input;
}

// Main function
int main() {
    srand(time(NULL));
    Fortune fortunes[MAX_FORTUNES];
    initFortunes(fortunes);

    char input[MAX_INPUT_LENGTH];
    while (1) {
        printf("Ask me anything...\n");
        char* question = getInput(input);

        if (strcmp(question, "exit") == 0) {
            break;
        } else if (strcmp(question, "add fortune") == 0) {
            char newFortune[MAX_FORTUNE_LENGTH];
            printf("Enter new fortune: ");
            fgets(newFortune, MAX_FORTUNE_LENGTH, stdin);
            newFortune[strcspn(newFortune, "\n")] = '\0';
            addFortune(fortunes, newFortune);
            printf("Fortune added.\n");
        } else {
            printFortune(fortunes);
        }
    }

    return 0;
}