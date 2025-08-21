//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Color codes for console output
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"

// Word count function
int word_count(char *str) {
    int count = 0;
    int in_word = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] != ' ' && str[i] != '\n' && str[i] != '\t') {
            if (!in_word) {
                count++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }

    return count;
}

// Main function
int main() {
    // Welcome message
    printf(GREEN "Welcome to the Word Count Tool!\n" RESET);
    printf("Enter a string to count the number of words: ");

    // Read the input string
    char str[1024];
    fgets(str, sizeof(str), stdin);

    // Count the words
    int count = word_count(str);

    // Display the result
    if (count == 1) {
        printf(CYAN "There is %d word in the string.\n" RESET, count);
    } else {
        printf(CYAN "There are %d words in the string.\n" RESET, count);
    }

    return 0;
}