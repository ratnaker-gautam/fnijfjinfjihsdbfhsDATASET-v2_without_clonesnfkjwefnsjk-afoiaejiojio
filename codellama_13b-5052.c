//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the number of occurrences of a word in a string
int count_occurrences(const char* string, const char* word) {
    int count = 0;
    char* str = strdup(string);
    char* token = strtok(str, " ");
    while (token != NULL) {
        if (strcmp(token, word) == 0) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    free(str);
    return count;
}

// Function to count the number of words in a string
int count_words(const char* string) {
    int count = 0;
    char* str = strdup(string);
    char* token = strtok(str, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    free(str);
    return count;
}

// Function to calculate the number of characters in a string
int count_characters(const char* string) {
    return strlen(string);
}

// Function to calculate the number of words in a string
int count_unique_words(const char* string) {
    int count = 0;
    char* str = strdup(string);
    char* token = strtok(str, " ");
    while (token != NULL) {
        if (count_occurrences(str, token) == 1) {
            count++;
        }
        token = strtok(NULL, " ");
    }
    free(str);
    return count;
}

// Function to calculate the average word length in a string
double average_word_length(const char* string) {
    int length = 0;
    int count = 0;
    char* str = strdup(string);
    char* token = strtok(str, " ");
    while (token != NULL) {
        length += strlen(token);
        count++;
        token = strtok(NULL, " ");
    }
    free(str);
    return (double)length / count;
}

// Function to calculate the average word length in a string
double average_unique_word_length(const char* string) {
    int length = 0;
    int count = 0;
    char* str = strdup(string);
    char* token = strtok(str, " ");
    while (token != NULL) {
        if (count_occurrences(str, token) == 1) {
            length += strlen(token);
            count++;
        }
        token = strtok(NULL, " ");
    }
    free(str);
    return (double)length / count;
}

int main() {
    char* string = "The quick brown fox jumps over the lazy dog.";
    printf("String: %s\n", string);
    printf("Number of words: %d\n", count_words(string));
    printf("Number of characters: %d\n", count_characters(string));
    printf("Number of unique words: %d\n", count_unique_words(string));
    printf("Average word length: %f\n", average_word_length(string));
    printf("Average unique word length: %f\n", average_unique_word_length(string));
    return 0;
}