//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 500
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

char *movie_reviews[] = {
    "This movie was absolutely amazing! I loved every second of it.",
    "I thought this movie was just okay. It had some good moments, but overall it was forgettable.",
    "This movie was terrible. I can't believe I wasted my time watching it.",
    "I fell asleep halfway through this movie. It was so boring!",
    "I laughed so hard during this movie! It was hilarious from start to finish.",
    "This movie was really intense. I was on the edge of my seat the whole time.",
    "I didn't understand what was going on in this movie. It was too confusing.",
    "The acting in this movie was terrible. I couldn't take it seriously.",
    "The special effects in this movie were amazing. It looked so real!",
    "I cried so much during this movie. It was so emotional."
};

int main() {
    char input_buffer[MAX_WORD_LENGTH];
    char *input_word;
    int num_words = 0;
    WordCount *word_counts = malloc(sizeof(WordCount) * MAX_WORDS);
    int num_word_counts = 0;
    int max_count = 0;
    int max_index = 0;

    // Read in the movie reviews
    for (int i = 0; i < sizeof(movie_reviews) / sizeof(movie_reviews[0]); i++) {
        strcpy(input_buffer, movie_reviews[i]);
        input_word = strtok(input_buffer, " ");
        while (input_word!= NULL) {
            num_words++;
            input_word = strtok(NULL, " ");
        }
    }

    // Count the frequency of each word
    input_word = strtok(movie_reviews[0], " ");
    while (input_word!= NULL) {
        for (int i = 0; i < num_word_counts; i++) {
            if (strcmp(input_word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (num_word_counts == MAX_WORDS) {
            break;
        }
        input_word = strtok(NULL, " ");
        if (num_word_counts == MAX_WORDS) {
            break;
        }
    }

    // Sort the word counts by frequency
    for (int i = 0; i < num_word_counts; i++) {
        for (int j = i + 1; j < num_word_counts; j++) {
            if (word_counts[i].count < word_counts[j].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }

    // Print the word counts
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free the memory
    free(word_counts);
    return 0;
}