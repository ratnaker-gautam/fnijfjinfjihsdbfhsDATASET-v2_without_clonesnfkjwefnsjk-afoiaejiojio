//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define ALPHABET_SIZE 26

// Function prototypes
void to_lowercase(char *str);
void count_characters(const char *text, int *count);
void display_character_counts(const int *count);

int main() {
    char input[MAX_LENGTH];
    int char_count[ALPHABET_SIZE] = {0};

    printf("Welcome to the Character Count Story!\n");
    printf("Please enter a paragraph of text (up to %d characters):\n", MAX_LENGTH - 1);
    
    // Read user input
    if (fgets(input, MAX_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input. Please try again.\n");
        return 1;
    }

    // Convert to lowercase and count characters
    to_lowercase(input);
    count_characters(input, char_count);

    // Display the count results
    display_character_counts(char_count);

    printf("\nThank you for sharing your story! Have a character-tastic day!\n");
    return 0;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void count_characters(const char *text, int *count) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            count[text[i] - 'a']++;
        }
    }
}

void display_character_counts(const int *count) {
    printf("\nCharacter frequency:\n");
    printf("---------------------------\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (count[i] > 0) {
            printf("'%c': %d time(s)\n", 'a' + i, count[i]);
        }
    }
    
    // Create a whimsical story based on character counts
    printf("\nAnd now, let’s create a little story with our findings!\n");
    printf("Once upon a time, there lived a character named 'A' who was so popular, it appeared %d times!\n", count[0]);
    
    for (int i = 1; i < ALPHABET_SIZE; i++) {
        if (count[i] > 0) {
            printf("Then there was 'c', who was a good friend of 'A', and appeared %d times, and they both loved to party with 'e' who appeared %d times!\n", count[i], count[4]);
        }
    }

    printf("Together, they formed the Alphabet Alliance and spread joy through letters, reminding everyone that every character counts!\n");
}