//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

// Function to count the number of words in a given string
int word_count(const char *str) {
    int word_count = 0;
    char *token;

    while ((token = strtok(str, " ")) != NULL) {
        if (strlen(token) >= MIN_WORD_LENGTH && strlen(token) <= MAX_WORD_LENGTH) {
            word_count++;
        }
    }

    return word_count;
}

// Function to print the word distribution of a given string
void word_distribution(const char *str) {
    int word_count[26];
    char *token;

    memset(word_count, 0, sizeof(word_count));

    while ((token = strtok(str, " ")) != NULL) {
        int index = token[0] - 'a';

        if (index >= 0 && index < 26) {
            word_count[index]++;
        }
    }

    for (int i = 0; i < 26; i++) {
        if (word_count[i] > 0) {
            printf("%c: %d\n", i + 'a', word_count[i]);
        }
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator

    // Generate a random string of words
    char str[100];
    for (int i = 0; i < 100; i++) {
        int index = rand() % 26;
        str[i] = index + 'a';
    }

    printf("Word count: %d\n", word_count(str));

    // Print the word distribution
    word_distribution(str);

    return 0;
}