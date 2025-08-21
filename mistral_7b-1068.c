//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define WORD_BUFFER_SIZE 64

typedef struct {
    char word[WORD_BUFFER_SIZE];
    int count;
} Word;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    Word word_list[128];
    int num_words = 0;
    char buffer[BUFFER_SIZE];

    while (fgets(buffer, BUFFER_SIZE, file)) {
        char *word_start = buffer;
        char *word_end;

        // Skip whitespace at the beginning of the line
        while (isspace(*word_start)) word_start++;

        // Read a word until a non-alphanumeric character or end of line
        word_end = word_start;
        while (isalnum(*word_end) || *word_end == '_') word_end++;

        // Store the word in a list and increment its count
        int i;
        for (i = 0; i < num_words; i++) {
            if (strncmp(word_list[i].word, word_start, word_end - word_start) == 0) {
                word_list[i].count++;
                break;
            }
        }

        if (i == num_words) {
            if (num_words >= sizeof(word_list) / sizeof(Word)) {
                fprintf(stderr, "Too many words\n");
                exit(1);
            }

            strncpy(word_list[num_words].word, word_start, word_end - word_start);
            word_list[num_words].count = 1;
            num_words++;
        }

        word_start = word_end;
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}