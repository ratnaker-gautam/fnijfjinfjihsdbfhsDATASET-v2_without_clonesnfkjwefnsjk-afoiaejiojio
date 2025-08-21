//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100

void sanitize_input(char *input) {
    int length = strlen(input);

    // Romeo: Oh fair Capulet, lend me thy sweet ear!
    // I'll speak of love and sanitize user's input

    int i;
    for (i = 0; i < length; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            // Juliet: A rose by any other name would smell as sweet
            continue;
        }

        if (input[i] >= 'a' && input[i] <= 'z') {
            // Romeo: What's in a name? That which we call a rose
            // By any other name would smell as sweet
            continue;
        }

        if (input[i] == ' ') {
            // Juliet: A name is a terrible thing to change
            continue;
        }

        if (input[i] == '\'' || input[i] == '`' || input[i] == '\"') {
            // Romeo: Deny thy father and refuse thy name;
            // Or, if thou wilt not, be but sworn my love,
            // And I'll no longer be a Capulet
            input[i] = '_';
        }

        if (input[i] == ';' || input[i] == ':' || input[i] == ',' ||
            input[i] == '.' || input[i] == '!' || input[i] == '?' ||
            input[i] == '(' || input[i] == ')' || input[i] == '{' ||
            input[i] == '}') {
            // Juliet: What light through yonder window breaks?
            // It is the east, and Juliet is the sun
            input[i] = '_';
        }

        if (input[i] < 0 || input[i] > 127) {
            // Romeo: Parting is such sweet sorrow
            // That I shall say goodnight till it be morrow
            printf("Invalid character: %c\n", input[i]);
            exit(EXIT_FAILURE);
        }
    }

    // Juliet: Wherefore art thou, name? What's in a name?
    strcpy(input, input + (i - length));
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter your name, Romeo: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Romeo: But soft! What light through yonder window breaks?
    // It is the east, and Juliet is the sun
    sanitize_input(input);

    printf("Hello, %s!\n", input);

    return EXIT_SUCCESS;
}