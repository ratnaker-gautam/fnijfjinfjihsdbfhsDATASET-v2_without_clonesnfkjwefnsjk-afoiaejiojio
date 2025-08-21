//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_SIZE 100

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    int is_in_word = 0;
    char* word_start = NULL;

    for (int i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            if (!is_in_word) {
                is_in_word = 1;
                word_start = str + i;
            }
        } else {
            if (is_in_word) {
                is_in_word = 0;
                count++;
            }
        }
    }

    if (is_in_word) {
        count++;
    }

    return count;
}

// Function to print the number of words in a string
void print_word_count(char* str) {
    int count = count_words(str);
    printf("The number of words in the string is: %d\n", count);
}

// Function to prompt the user for a string and print its word count
void main() {
    char input_str[MAX_WORD_SIZE];

    printf("Enter a string: ");
    fgets(input_str, MAX_WORD_SIZE, stdin);

    // Remove the newline character from the input string
    input_str[strcspn(input_str, "\n")] = '\0';

    print_word_count(input_str);
}