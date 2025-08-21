//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

void print_instructions() {
    printf("Welcome to the C Cat Language Translator!\n");
    printf("This program will translate your C code to Catish!\n");
    printf("To quit, just type 'exit'.\n\n");
    printf("Example: 'int main()' becomes 'meow main()'.\n");
}

char *translate_to_catish(const char *input) {
    char *catish = (char *)malloc(MAX_LENGTH);
    if (!catish) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case 'a': case 'A':
                // 'a' becomes 'mew'
                strcpy(&catish[j], "mew");
                j += 3;
                break;
            case 'e': case 'E':
                // 'e' becomes 'meow'
                strcpy(&catish[j], "meow");
                j += 4;
                break;
            case 'i': case 'I':
                // 'i' becomes 'purr'
                strcpy(&catish[j], "purr");
                j += 4;
                break;
            case 'o': case 'O':
                // 'o' becomes 'hiss'
                strcpy(&catish[j], "hiss");
                j += 4;
                break;
            case 'u': case 'U':
                // 'u' becomes 'nyaa'
                strcpy(&catish[j], "nyaa");
                j += 4;
                break;
            case ' ':
                // maintain spaces
                catish[j++] = ' ';
                break;
            case '\n':
                // maintain line breaks
                catish[j++] = '\n';
                break;
            default:
                // other characters remain unchanged
                catish[j++] = input[i];
                break;
        }
    }
    catish[j] = '\0';
    return catish;
}

int main() {
    char input[MAX_LENGTH];

    print_instructions();

    while (1) {
        printf("Enter C code (or type 'exit' to quit): ");
        if (fgets(input, MAX_LENGTH, stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Trim newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            break;
        }

        char *translated = translate_to_catish(input);
        printf("Catish Translation: %s\n", translated);
        free(translated);
    }

    printf("Thanks for using the C Cat Language Translator! Have a purr-fect day!\n");
    return 0;
}