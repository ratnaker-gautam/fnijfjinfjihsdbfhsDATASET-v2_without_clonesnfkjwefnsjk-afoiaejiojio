//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define CAT_WORDS 5

void toCatLanguage(char *input, char *output) {
    char *words[CAT_WORDS] = {"meow", "purr", "hiss", "scratch", "nap"};
    char *token = strtok(input, " ");
    int index = 0;

    while (token != NULL) {
        index = rand() % CAT_WORDS; // Select a random cat word
        strcat(output, token);
        strcat(output, " ");
        strcat(output, words[index]);
        strcat(output, " ");
        token = strtok(NULL, " ");
    }
}

void translate(char *input) {
    char output[MAX_LENGTH] = "";
    toCatLanguage(input, output);
    printf("Cat Language Translation: %s\n", output);
}

void displayInstructions() {
    printf("Cat Language Translator\n");
    printf("------------------------\n");
    printf("Enter a sentence, and it will be translated to Cat Language!\n");
    printf("Type 'exit' to quit the program.\n\n");
}

int main() {
    char input[MAX_LENGTH];

    displayInstructions();

    while (1) {
        printf("You: ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Until next time... meow!\n");
            break;
        }

        translate(input);
    }

    return 0;
}