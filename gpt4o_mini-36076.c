//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Forsooth, in this grand tale, we shall count the words of woe
int word_count(const char *line) {
    int count = 0;
    int in_word = 0; // To determine if we are in a word or not

    while (*line) {
        if (*line == ' ' || *line == '\n' || *line == '\t') {
            in_word = 0; // We are not in a word
        } else if (in_word == 0) {
            in_word = 1; // We found a new word
            count++;
        }
        line++;
    }
    return count; // Return the count of words, fair and square
}

// O! A magnificent function to open the sacred parchment
void count_words_in_file(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int total_word_count = 0;

    // Approach the noble file, with reverence and grace
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("O! My heart doth break! Could not open the file!");
        return; // Exit in despair if the file is not found
    }

    // Read each line, as if reading sonnets of old
    while (fgets(line, sizeof(line), file)) {
        total_word_count += word_count(line); // Count words in the line
    }

    // Beyond the measure of words, our result shall be told
    printf("In this tale, there be a total of %d words, so bold!\n", total_word_count);

    // Close the file, a final farewell
    fclose(file);
}

// Behold! The main function of our tragic play
int main(int argc, char *argv[]) {
    // A preface, upon entering this grand stage
    if (argc < 2) {
        printf("O! Thou must provide the scroll of text as an argument.\n");
        printf("Usage: ./word_count_tool <filename>\n");
        return 1; // Exit with a heavy heart, alas!
    }

    // With a flourish, we commence the counting of our words
    count_words_in_file(argv[1]);

    return 0; // The curtain falls, the play concludes
}