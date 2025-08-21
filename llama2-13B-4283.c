//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_WORDS 100

// Function to count the number of words in a given string
int word_count(const char *str) {
    int words = 0;
    char *token;

    while ((token = strtok(str, " \t\n")) != NULL) {
        words++;
    }

    return words;
}

// Function to calculate the average word length in a given string
double avg_word_length(const char *str) {
    int i = 0;
    double sum = 0;
    char *token;

    while ((token = strtok(str, " \t\n")) != NULL) {
        sum += strlen(token);
        i++;
    }

    return sum / i;
}

// Function to calculate the similarity between two strings
double similarity(const char *str1, const char *str2) {
    int words1 = word_count(str1);
    int words2 = word_count(str2);
    double avg_word_len1 = avg_word_length(str1);
    double avg_word_len2 = avg_word_length(str2);
    double sum = 0;

    for (int i = 0; i < words1; i++) {
        char *token1 = strtok(str1, " \t\n");
        char *token2 = strtok(str2, " \t\n");

        if (strcmp(token1, token2) == 0) {
            sum++;
        }
    }

    return (double)sum / (words1 + words2);
}

int main() {
    char str1[] = "The quick brown fox jumps over the lazy dog";
    char str2[] = "The slow brown fox jumps over the lazy cat";

    printf("Word count for str1: %d\n", word_count(str1));
    printf("Word count for str2: %d\n", word_count(str2));

    printf("Average word length for str1: %.2f\n", avg_word_length(str1));
    printf("Average word length for str2: %.2f\n", avg_word_length(str2));

    printf("Similarity between str1 and str2: %.2f\n", similarity(str1, str2));

    return 0;
}