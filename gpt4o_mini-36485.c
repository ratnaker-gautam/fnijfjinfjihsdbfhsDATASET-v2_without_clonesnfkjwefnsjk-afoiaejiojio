//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE 256
#define MAX_WORDS 64
#define MAX_VOCAB 128

const char *cat_words[MAX_VOCAB][2] = {
    {"human", "meow"}, {"cat", "purrr"}, {"hello", "nyan"},
    {"food", "munch"}, {"friend", "purr"},
    {"love", "purrs"}, {"play", "chase"}, {"sleep", "zzz"}, 
    {"yes", "yow"}, {"no", "hiss"}, {"goodbye", "meow~"},
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

char* translate_to_cat(char *input) {
    static char output[MAX_LINE * 2];
    output[0] = '\0'; // Initialize output as empty

    char *token = strtok(input, " ");
    while (token != NULL) {
        to_lowercase(token);
        bool found = false;
        
        for (int i = 0; i < MAX_VOCAB; i++) {
            if (strcmp(token, cat_words[i][0]) == 0) {
                strcat(output, cat_words[i][1]);
                strcat(output, " ");
                found = true;
                break;
            }
        }

        if (!found) {
            strcat(output, token);
            strcat(output, " ");
        }
        
        token = strtok(NULL, " ");
    }

    return output;
}

void display_instructions() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Enter a sentence in human language and I will translate it to Cat Language.\n");
    printf("Type 'exit' to quit the program.\n");
}

int main() {
    char input[MAX_LINE];

    display_instructions();

    while (true) {
        printf("\nEnter your sentence: ");
        fgets(input, sizeof(input), stdin);
        // Remove newline character from input if it exists
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! May your days be filled with purrs.\n");
            break;
        }

        printf("Cat Translation: %s\n", translate_to_cat(input));
    }

    return 0;
}