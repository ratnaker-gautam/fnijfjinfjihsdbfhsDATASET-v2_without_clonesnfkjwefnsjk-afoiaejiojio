//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Probability distribution of word lengths
static const int word_length_dist[26] = {
    1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12
};

// Frequency of words in the dictionary
static const int word_frequency[26] = {
    5, 5, 4, 4, 3, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

// Function to check if a word is a valid English word
int is_valid_word(char *word) {
    int i, j;
    for (i = 0; i < strlen(word); i++) {
        if (word[i] < 'a' || word[i] > 'z') {
            return 0;
        }
        j = word_length_dist[word[i] - 'a'];
        if (j == 0) {
            return 0;
        }
        if (i >= j) {
            return 0;
        }
    }
    return 1;
}

// Function to check the spelling of a word
int check_spelling(char *word) {
    int i, j, k;
    for (i = 0; i < strlen(word); i++) {
        j = word_length_dist[word[i] - 'a'];
        if (j == 0) {
            return 0;
        }
        for (k = 0; k < j; k++) {
            if (word[i + k] != word[i + k]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    char word[100];
    int correct = 0;
    int attempts = 0;

    while (1) {
        attempts++;
        printf("Guess a word: ");
        fgets(word, 100, stdin);

        if (is_valid_word(word)) {
            if (check_spelling(word)) {
                correct++;
                printf("Correct! The word is %s\n", word);
            } else {
                printf("Incorrect. The word is %s\n", word);
            }
        } else {
            printf("Invalid word. Please try again.\n");
        }

        if (attempts >= 10) {
            break;
        }
    }

    printf("You got %d out of 10 correct.\n", correct);
    return 0;
}