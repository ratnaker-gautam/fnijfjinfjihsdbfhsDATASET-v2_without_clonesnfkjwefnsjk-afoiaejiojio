//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

// Function to translate 'C' phrases to 'Cat' language
char* translate_to_cat(char* phrase) {
    static char translated[MAX_LEN];
    int index = 0;

    for (int i = 0; phrase[i] != '\0'; i++) {
        switch (phrase[i]) {
            case 'a':
            case 'A':
                strcpy(&translated[index], "meow-mew");
                index += strlen("meow-mew");
                break;
            case 'b':
            case 'B':
                strcpy(&translated[index], "purr-purr");
                index += strlen("purr-purr");
                break;
            case 'c':
            case 'C':
                strcpy(&translated[index], "hiss-hiss");
                index += strlen("hiss-hiss");
                break;
            case 'd':
            case 'D':
                strcpy(&translated[index], "paw-paw");
                index += strlen("paw-paw");
                break;
            case 'e':
            case 'E':
                strcpy(&translated[index], "mew-mew");
                index += strlen("mew-mew");
                break;
            case 'f':
            case 'F':
                strcpy(&translated[index], "meowww");
                index += strlen("meowww");
                break;
            case 'g':
            case 'G':
                strcpy(&translated[index], "purr");
                index += strlen("purr");
                break;
            case 'h':
            case 'H':
                strcpy(&translated[index], "whiskers");
                index += strlen("whiskers");
                break;
            case 'i':
            case 'I':
                strcpy(&translated[index], "mew!");
                index += strlen("mew!");
                break;
            case 'j':
            case 'J':
                strcpy(&translated[index], "meow!");
                index += strlen("meow!");
                break;
            case 'k':
            case 'K':
                strcpy(&translated[index], "purr~");
                index += strlen("purr~");
                break;
            case 'l':
            case 'L':
                strcpy(&translated[index], "snuggle");
                index += strlen("snuggle");
                break;
            case 'm':
            case 'M':
                strcpy(&translated[index], "catnap");
                index += strlen("catnap");
                break;
            case 'n':
            case 'N':
                strcpy(&translated[index], "nuzzle");
                index += strlen("nuzzle");
                break;
            case 'o':
            case 'O':
                strcpy(&translated[index], "kitty");
                index += strlen("kitty");
                break;
            case 'p':
            case 'P':
                strcpy(&translated[index], "purr~~");
                index += strlen("purr~~");
                break;
            case 'q':
            case 'Q':
                strcpy(&translated[index], "mewww");
                index += strlen("mewww");
                break;
            case 'r':
            case 'R':
                strcpy(&translated[index], "scratch");
                index += strlen("scratch");
                break;
            case 's':
            case 'S':
                strcpy(&translated[index], "slurp");
                index += strlen("slurp");
                break;
            case 't':
            case 'T':
                strcpy(&translated[index], "twitchy-tail");
                index += strlen("twitchy-tail");
                break;
            case 'u':
            case 'U':
                strcpy(&translated[index], "mewtastic");
                index += strlen("mewtastic");
                break;
            case 'v':
            case 'V':
                strcpy(&translated[index], "vroom-vroom");
                index += strlen("vroom-vroom");
                break;
            case 'w':
            case 'W':
                strcpy(&translated[index], "wheeze");
                index += strlen("wheeze");
                break;
            case 'x':
            case 'X':
                strcpy(&translated[index], "xenocat");
                index += strlen("xenocat");
                break;
            case 'y':
            case 'Y':
                strcpy(&translated[index], "yawn");
                index += strlen("yawn");
                break;
            case 'z':
            case 'Z':
                strcpy(&translated[index], "zig-zag");
                index += strlen("zig-zag");
                break;
            case ' ':
                strcpy(&translated[index], "   "); // Maintain spaces
                index += 3;
                break;
            default:
                translated[index++] = phrase[i]; // Keep untranslatable characters
                break;
        }
    }
    translated[index] = '\0'; // Null-terminate the string
    return translated;
}


int main() {
    char input[MAX_LEN];
    printf("Welcome to the Cheerful Cat Language Translator! \n");
    printf("Please enter a phrase to translate into Cat language (Type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove the newline character
        
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator! Bye-bye! \n");
            break;
        }

        char* translated = translate_to_cat(input);
        printf("Cat Language: %s\n", translated);
    }

    return 0;
}