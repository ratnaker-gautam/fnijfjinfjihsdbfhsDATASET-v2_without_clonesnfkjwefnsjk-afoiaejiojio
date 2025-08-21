//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 100
#define MAX_PARAGRAPHS 100
#define MAX_STORIES 100

// Function prototypes
void generate_story(void);
void generate_paragraph(int num_paragraphs, int story_index);
void generate_sentence(int num_sentences, int story_index);
void generate_word(int num_words, int story_index);

int main(void) {
    srand(time(NULL)); // Seed the random number generator

    int num_stories = rand() % MAX_STORIES + 1; // Generate a random number of stories to generate

    for (int i = 0; i < num_stories; i++) {
        generate_story();
    }

    return 0;
}

void generate_story(void) {
    int num_paragraphs = rand() % MAX_PARAGRAPHS + 1; // Generate a random number of paragraphs
    int num_sentences = rand() % MAX_SENTENCES + 1; // Generate a random number of sentences
    int num_words = rand() % MAX_WORDS + 1; // Generate a random number of words

    for (int j = 0; j < num_paragraphs; j++) {
        generate_paragraph(num_sentences, j);
    }
}

void generate_paragraph(int num_sentences, int story_index) {
    for (int k = 0; k < num_sentences; k++) {
        generate_sentence(rand() % MAX_SENTENCES + 1, story_index);
    }
}

void generate_sentence(int num_words, int story_index) {
    char sentence[100]; // Maximum sentence length of 100 characters

    for (int l = 0; l < num_words; l++) {
        char word[20]; // Maximum word length of 20 characters
        generate_word(strlen(word), story_index);
        strcat(sentence, word);
        strcat(sentence, " ");
    }

    printf("%s\n", sentence);
}

void generate_word(int num_chars, int story_index) {
    char word[20]; // Maximum word length of 20 characters

    for (int m = 0; m < num_chars; m++) {
        word[m] = rand() % 26 + 'a'; // Generate a random lowercase letter
    }

    printf("%s ", word);
}