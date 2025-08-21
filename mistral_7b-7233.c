//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char symbol;
    int value;
} Token;

void translate(char *input, char *output) {
    Token tokens[26];
    int i, j, index = 0;

    for (i = 0; i < 26; i++) {
        tokens[i].symbol = 'A' + i;
        tokens[i].value = i + 1;
    }

    for (i = 0; input[i] != '\0'; i++) {
        if (isalpha(input[i])) {
            for (j = 0; j < 26; j++) {
                if (input[i] == tokens[j].symbol) {
                    output[index++] = tokens[j].value + '0';
                    break;
                }
            }
        } else {
            output[index++] = input[i];
        }
    }

    output[index] = '\0';
}

void print_instructions() {
    printf("\n***** Welcome to CAT Language Translator *****\n");
    printf("Translate English words into CAT Language.\n");
    printf("Enter 'quit' to exit the program.\n");
}

int main() {
    char input[100], output[100];
    int choice;

    print_instructions();

    while (1) {
        printf("\nEnter English word: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        translate(input, output);

        printf("\nCAT Language Translation:\n");
        printf("Input: %s\n", input);
        printf("Output: %s\n", output);

        printf("\nEnter next English word: ");
    }

    return 0;
}