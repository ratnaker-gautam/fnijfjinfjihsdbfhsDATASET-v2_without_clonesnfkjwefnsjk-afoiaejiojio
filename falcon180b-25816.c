//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char input_line[MAX_WORD_LENGTH];
    char delimiters[] = ",.?!;:\"'()[]{}<>";
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        exit(1);
    }

    // Read input file and count words
    while (fgets(input_line, sizeof(input_line), input_file)!= NULL) {
        int j = 0;
        char *word_start = input_line;

        // Convert input line to lowercase
        for (i = 0; input_line[i]!= '\0'; i++) {
            input_line[i] = tolower(input_line[i]);
        }

        // Count number of words
        while (j < MAX_WORDS && input_line[0]!= '\0') {
            // Find start of next word
            char *delimiter = strpbrk(word_start, delimiters);
            if (delimiter == NULL) {
                delimiter = word_start + strlen(word_start);
            }

            // Copy word to struct and update count
            strncpy(word_counts[j].word, word_start, sizeof(word_counts[j].word));
            word_counts[j].count = 1;

            // Move to start of next word
            word_start = delimiter + 1;
            j++;
        }
        num_words = j;
    }

    // Close input file
    fclose(input_file);

    // Print word counts
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}