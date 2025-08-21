//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SYLLABLE_COUNT 5
#define WORD_SUBSTITUTION 2
#define RHYME_MATCHING 3

// Function to generate a random word
char *generate_random_word(void) {
    char word[50];
    srand(time(NULL));
    int i = 0;

    while (i < 50) {
        word[i] = 'a' + (rand() % 26);
        i++;
    }

    return word;
}

// Function to count syllables in a word
int syllable_count(char *word) {
    int i = 0;
    int syllable_count = 0;

    while (word[i] != '\0') {
        if (word[i] == ' ' || word[i] == '\t') {
            syllable_count++;
        }
        i++;
    }

    return syllable_count;
}

// Function to check for rhyme
int rhyme_matching(char *word1, char *word2) {
    int i = 0;
    int j = 0;

    while (i < strlen(word1) && j < strlen(word2)) {
        if (word1[i] == word2[j]) {
            i++;
            j++;
        } else {
            break;
        }
    }

    if (i == strlen(word1) && j == strlen(word2)) {
        return 1;
    } else {
        return 0;
    }
}

int main(void) {
    char *word1 = generate_random_word();
    char *word2 = generate_random_word();
    char *word3 = generate_random_word();
    int syllable_count1 = syllable_count(word1);
    int syllable_count2 = syllable_count(word2);
    int syllable_count3 = syllable_count(word3);
    int rhyme_match = 0;

    // Generate a random word and check if it rhymes with the previous word
    while (1) {
        word3 = generate_random_word();
        rhyme_match = rhyme_matching(word1, word3);

        if (rhyme_match == 1) {
            break;
        }
    }

    // Print the poem
    printf("A poem of %d syllables, with a random word\n", syllable_count1 + syllable_count2 + syllable_count3);
    printf("The first word is: %s\n", word1);
    printf("The second word is: %s\n", word2);
    printf("The third word is: %s\n", word3);

    return 0;
}