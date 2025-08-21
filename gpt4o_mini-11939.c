//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert a single character to Cat Language
char charToCat(char ch) {
    switch (ch) {
        case 'a':
            return 'm'; // 'a' becomes 'm'
        case 'b':
            return 'e'; // 'b' becomes 'e'
        case 'c':
            return 'o'; // 'c' becomes 'o'
        case 'd':
            return 'w'; // 'd' becomes 'w'
        case 'e':
            return 'n'; // 'e' becomes 'n'
        case 'f':
            return 'k'; // 'f' becomes 'k'
        case 'g':
            return 'p'; // 'g' becomes 'p'
        case 'h':
            return 'u'; // 'h' becomes 'u'
        case 'i':
            return 'y'; // 'i' becomes 'y'
        case 'j':
            return 't'; // 'j' becomes 't'
        case 'k':
            return 'x'; // 'k' becomes 'x'
        case 'l':
            return 's'; // 'l' becomes 's'
        case 'm':
            return 'q'; // 'm' becomes 'q'
        case 'n':
            return 'z'; // 'n' becomes 'z'
        case 'o':
            return 'h'; // 'o' becomes 'h'
        case 'p':
            return 'f'; // 'p' becomes 'f'
        case 'q':
            return 'g'; // 'q' becomes 'g'
        case 'r':
            return 'r'; // 'r' remains 'r'
        case 's':
            return 'a'; // 's' becomes 'a'
        case 't':
            return 'i'; // 't' becomes 'i'
        case 'u':
            return 'v'; // 'u' becomes 'v'
        case 'v':
            return 'j'; // 'v' becomes 'j'
        case 'w':
            return 'c'; // 'w' becomes 'c'
        case 'x':
            return 'd'; // 'x' becomes 'd'
        case 'y':
            return 'l'; // 'y' becomes 'l'
        case 'z':
            return 't'; // 'z' becomes 't'
        default:
            return ch; // Leave other characters unchanged
    }
}

// Function to convert a string to Cat Language
void stringToCat(const char* input, char* output) {
    int i = 0;
    while (input[i] != '\0') {
        char loweredChar = tolower(input[i]);
        output[i] = charToCat(loweredChar);
        i++;
    }
    output[i] = '\0'; // Null-terminate the output string
}

// Main function for the Cat Language Translator
int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the C Cat Language Translator! \n");
    printf("Type the phrase you wish to transform into Cat Language!\n");
    printf("Type 'exit' to quit at any time.\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye! Thanks for using the C Cat Language Translator.\n");
            break;
        }

        stringToCat(input, output);
        printf("Cat Language: %s\n", output);
    }

    return 0;
}