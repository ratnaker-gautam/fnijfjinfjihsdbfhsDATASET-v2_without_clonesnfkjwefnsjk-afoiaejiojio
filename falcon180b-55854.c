//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 64

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1024];
    char *word;
    int word_count = 0;
    int line_count = 0;
    struct word_count words[MAX_WORDS];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        line_count++;

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Parse words
        word = strtok(line, " \t\n\r\f\v.,!?;:\"'`-");
        while (word!= NULL) {
            word_count++;

            if (word_count >= MAX_WORDS) {
                fprintf(stderr, "Error: Too many unique words (max %d)\n", MAX_WORDS);
                return 1;
            }

            if (strlen(word) >= MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: Word length exceeds maximum (%d)\n", MAX_WORD_LENGTH);
                return 1;
            }

            strcpy(words[word_count].word, word);
            words[word_count].count = 1;

            word = strtok(NULL, " \t\n\r\f\v.,!? ;:\"'`-");
        }
    }

    fclose(input_file);

    // Sort words alphabetically
    qsort(words, word_count, sizeof(struct word_count), compare_words);

    // Print word count
    printf("Total words: %d\n", word_count);
    printf("Total lines: %d\n", line_count);
    printf("Unique words:\n");

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}