//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1000

// Function to count words in a given string
int countWords(char *input) {
    int inWord = 0;
    int count = 0;
    
    while (*input) {
        if (isspace(*input)) {
            if (inWord) {
                inWord = 0;
            }
        } else {
            if (!inWord) {
                inWord = 1;
                count++;
            }
        }
        input++;
    }
    return count;
}

void welcomeMessage() {
    printf("🌟 Welcome to the Happy C Word Count Tool! 🌟\n");
    printf("Please enter some text, and I will count the words for you! 😊\n");
    printf("Type 'exit' to finish. Let's have some fun! 🎉\n");
}

void exitMessage() {
    printf("Thank you for using the Happy C Word Count Tool! 🎈\n");
    printf("Remember, every word you type is a treasure! Until next time! ✨\n");
}

int main() {
    char input[MAX_INPUT];

    welcomeMessage();

    while (1) {
        printf("\nPlease enter your text: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove the newline character from fgets
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        int wordCount = countWords(input);
        printf("🎉 You typed: \"%s\"\n", input);
        printf("😊 The word count is: %d\n\n", wordCount);
    }

    exitMessage();
    return 0;
}