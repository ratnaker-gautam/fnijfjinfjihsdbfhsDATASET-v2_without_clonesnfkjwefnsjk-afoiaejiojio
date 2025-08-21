//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount *word_counts = NULL;
    int num_words = 0;
    int num_lines = 0;

    // Open the file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    // Read the file and count the words
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_lines++;

        // Split the line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert the word to lowercase and remove any punctuation
            char *word_ptr = token;
            while (*word_ptr!= '\0') {
                if (!isalnum(*word_ptr)) {
                    *word_ptr = '\0';
                }
                word_ptr++;
            }

            // Add the word to the word count hash table
            WordCount *word_count = NULL;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (word_count == NULL) {
                word_counts = realloc(word_counts, sizeof(WordCount) * (num_words + 1));
                word_count = &word_counts[num_words];
                num_words++;
                strcpy(word_count->word, word);
                word_count->count = 1;
            }
        }
    }

    // Close the file
    fclose(file);

    // Print the word counts
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Print the number of lines
    printf("\nNumber of lines: %d\n", num_lines);

    return 0;
}