//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define CAT_WORDS 12

const char *catDictionary[CAT_WORDS][2] = {
    {"meow", "hello"},
    {"purrr", "happy"},
    {"hiss", "danger"},
    {"mew", "please"},
    {"yowl", "look"},
    {"catnip", "dream"},
    {"pounce", "surprise"},
    {"purrs", "comfort"},
    {"tail", "fancy"},
    {"scratching", "exploring"},
    {"whiskers", "wisdom"},
    {"nap", "rest"}
};

void surrealistMeowVision() {
    printf("In the twilight of the cat world's essence,\n");
    printf("The whispers of the universe converge,\n");
    printf("A symphony of fur and intuition,\n");
    printf("Let us transcend the meow into conscious prose.\n\n");
}

void translateToCat(const char *input, char *output) {
    char *token = strtok(input, " ");
    output[0] = '\0'; // Start with an empty output string

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < CAT_WORDS; i++) {
            if (strcasecmp(token, catDictionary[i][1]) == 0) {
                strcat(output, catDictionary[i][0]);
                strcat(output, " ");
                found = 1;
                break;
            }
        }
        if (!found) {
            strcat(output, token); // Keep the word if no translation found
            strcat(output, " ");
        }
        token = strtok(NULL, " ");
    }
}

void surrealistWhiskersDance() {
    printf("Here we embrace the nocturnal gleam,\n");
    printf("A constellation of thoughts skewed by shadows,\n");
    printf("Paws brushing against the fabric of reality,\n");
    printf("Unraveling the kaleidoscope of meaning.\n\n");
}

int main() {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];
    
    surrealistMeowVision();

    printf("Enter your message in human language (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, BUFFER_SIZE, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            surrealistWhiskersDance();
            break;
        }

        translateToCat(input, output);
        
        printf("Cat Translation: %s\n", output);
    }
    
    return 0;
}