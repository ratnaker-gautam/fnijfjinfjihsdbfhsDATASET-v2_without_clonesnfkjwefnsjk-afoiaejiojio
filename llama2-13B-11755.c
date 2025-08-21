//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 50

// Function to check if a word is correctly spelled
int is_word_correctly_spelled(const char *word) {
    // Check for invalid characters
    if (strpbrk(word, "><,;") != NULL) {
        return 0;
    }

    // Check for double letters
    for (int i = 0; i < strlen(word); i++) {
        if (word[i] == word[i + 1]) {
            return 0;
        }
    }

    // Check for word length
    if (strlen(word) < 3 || strlen(word) > MAX_WORD_LENGTH) {
        return 0;
    }

    return 1;
}

// Function to check if a sentence is correctly spelled
int is_sentence_correctly_spelled(const char *sentence) {
    int word_count = 0;
    int correctly_spelled_words = 0;

    // Iterate over each word in the sentence
    for (char *word = strtok(sentence, " "); word != NULL; word = strtok(NULL, " ")) {
        if (is_word_correctly_spelled(word)) {
            correctly_spelled_words++;
        } else {
            word_count++;
        }
    }

    // Check if all words are correctly spelled
    if (correctly_spelled_words == word_count) {
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    // Test sentences
    char sentence1[] = "The cat sat on the mat.";
    char sentence2[] = "The dog ran acrss the field.";
    char sentence3[] = "The teacher gave the student a homework assignment.";

    // Check if sentences are correctly spelled
    if (is_sentence_correctly_spelled(sentence1)) {
        printf("Sentence 1 is correctly spelled.\n");
    } else {
        printf("Sentence 1 contains spelling errors.\n");
    }

    if (is_sentence_correctly_spelled(sentence2)) {
        printf("Sentence 2 is correctly spelled.\n");
    } else {
        printf("Sentence 2 contains spelling errors.\n");
    }

    if (is_sentence_correctly_spelled(sentence3)) {
        printf("Sentence 3 is correctly spelled.\n");
    } else {
        printf("Sentence 3 contains spelling errors.\n");
    }

    return 0;
}