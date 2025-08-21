//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
// Unique C Word Count Tool example program in a paranoid style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store word count
typedef struct {
    int count;
    char *word;
} word_count_t;

// Function to get word count
int get_word_count(char *text) {
    int count = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to get word count with duplicates
int get_word_count_with_duplicates(char *text) {
    int count = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to get unique word count
int get_unique_word_count(char *text) {
    int count = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to print word count
void print_word_count(char *text) {
    int total_count = get_word_count(text);
    int total_count_with_duplicates = get_word_count_with_duplicates(text);
    int unique_count = get_unique_word_count(text);
    printf("Total word count: %d\n", total_count);
    printf("Total word count with duplicates: %d\n", total_count_with_duplicates);
    printf("Unique word count: %d\n", unique_count);
}

// Main function
int main() {
    char text[1024];
    printf("Enter text: ");
    fgets(text, 1024, stdin);
    print_word_count(text);
    return 0;
}