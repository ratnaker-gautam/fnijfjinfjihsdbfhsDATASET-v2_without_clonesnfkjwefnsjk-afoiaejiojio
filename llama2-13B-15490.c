//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WORD_COUNT 10
#define WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

// Function to generate a random sentence
void generate_sentence(char *sentence) {
    int i, j, word_count;
    word_count = WORD_COUNT;

    // Generate random words
    for (i = 0; i < word_count; i++) {
        char word[WORD_LENGTH + 1];
        do {
            // Generate a random word
            srand(time(NULL));
            word[0] = 'a' + (rand() % 26);
            for (j = 1; j < WORD_LENGTH; j++) {
                word[j] = 'a' + (rand() % 26);
            }
            word[WORD_LENGTH] = '\0';
        } while (strchr("aeiou", word[0]) != NULL);

        // Add word to sentence
        strcat(sentence, word);
        strcat(sentence, " ");
    }

    // Truncate sentence to maximum length
    if (strlen(sentence) > MAX_SENTENCE_LENGTH) {
        sentence[MAX_SENTENCE_LENGTH] = '\0';
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH + 1];

    // Generate a random sentence
    generate_sentence(sentence);

    // Print the sentence
    printf("The sentence is: %s\n", sentence);

    return 0;
}