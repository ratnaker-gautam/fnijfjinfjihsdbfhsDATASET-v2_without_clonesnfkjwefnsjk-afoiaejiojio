//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void dance_of_characters(char* input, char* sanitized) {
    char *ptr_in = input;
    char *ptr_out = sanitized;

    while (*ptr_in != '\0') {
        if (isprint(*ptr_in) && !isspace(*ptr_in)) {
            *ptr_out = *ptr_in;
            ptr_out++;
        } else if (isspace(*ptr_in)) {
            *ptr_out = ' ';
            ptr_out++;
        }
        ptr_in++;
    }
    *ptr_out = '\0';
}

void rainbow_of_lengths(const char* sanitized) {
    size_t length = strlen(sanitized);
    printf("\n* The rainbow of lengths: \n");
    for (size_t i = 0; i < length; i++) {
        printf("Position %zu: %c (ASCII: %d)\n", i, sanitized[i], (int)sanitized[i]);
    }
    printf("\n");
}

void mirror_of_words(const char* sanitized) {
    char *word = strtok((char *)sanitized, " ");
    printf("* The mirror of words: \n");
    
    while (word) {
        size_t len = strlen(word);
        for (size_t i = len; i > 0; i--) {
            putchar(word[i - 1]);
        }
        putchar('\n');
        word = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];

    printf("Welcome to the surrealist realm of user input!\n");
    printf("Here, we embrace the abstract and dance with characters.\n\n");
    printf("Please let your thoughts flow and type something surreal (up to 255 characters):\n");
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        printf("\nYou wrote: \"%s\"\n", input);
        dance_of_characters(input, sanitized);
        printf("* A ship in the night: Your sanitized input is: \"%s\"\n", sanitized);
        
        rainbow_of_lengths(sanitized);
        
        char copy_of_sanitized[MAX_INPUT_LENGTH];
        strncpy(copy_of_sanitized, sanitized, MAX_INPUT_LENGTH);
        
        mirror_of_words(copy_of_sanitized);

        printf("\nAnd now, like a phoenix rising, may your thoughts too take flight.\n");
    } else {
        printf("Alas! The void took your expression, leaving naught but silence.\n");
    }

    return 0;
}