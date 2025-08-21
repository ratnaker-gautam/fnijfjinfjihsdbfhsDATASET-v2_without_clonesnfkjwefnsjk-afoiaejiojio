//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

// Function to remove punctuation and convert to lowercase
void clean_string(char* str) {
    int i = 0;
    while (str[i]) {
        if (!isspace(str[i]) &&!ispunct(str[i])) {
            str[i] = tolower(str[i]);
        }
        i++;
    }
}

// Function to split string into words and count them
void count_words(char* str, int* num_words) {
    int i = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        if (*word!= '\0') {
            (*num_words)++;
        }
        word = strtok(NULL, " ");
        i++;
        if (i >= MAX_NUM_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }
    }
}

// Function to print word count
void print_word_count(int num_words) {
    if (num_words == 1) {
        printf("1 word\n");
    } else {
        printf("%d words\n", num_words);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    int num_words = 0;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Clean input string
    clean_string(input);

    // Count number of words
    count_words(input, &num_words);

    // Print word count
    print_word_count(num_words);

    return 0;
}