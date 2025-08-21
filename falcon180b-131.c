//Falcon-180B DATASET v1.0 Category: Educational ; Style: optimized
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    char input_text[1000];
    char word[MAX_WORD_LEN];
    char *token;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Get input text from user
    printf("Enter input text: ");
    fgets(input_text, 1000, stdin);

    // Remove newline character
    input_text[strcspn(input_text, "\n")] = '\0';

    // Convert input text to lowercase
    for (i = 0; i < strlen(input_text); i++) {
        input_text[i] = tolower(input_text[i]);
    }

    // Tokenize input text
    token = strtok(input_text, " ");
    while (token!= NULL) {
        // Check if we have reached the maximum number of words
        if (num_words >= MAX_WORDS) {
            printf("Maximum number of words reached.\n");
            break;
        }

        // Check if the token is a valid word
        if (strlen(token) < 2) {
            printf("Invalid word: %s\n", token);
            continue;
        }

        // Check if the word already exists
        for (j = 0; j < num_words; j++) {
            if (strcmp(word_counts[j].word, token) == 0) {
                word_counts[j].count++;
                break;
            }
        }

        // Add new word to word_counts array
        if (j == num_words) {
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
        }

        token = strtok(NULL, " ");
    }

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}