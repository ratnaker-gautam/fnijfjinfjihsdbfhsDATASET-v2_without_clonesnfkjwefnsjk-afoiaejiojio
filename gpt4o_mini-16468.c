//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return strcmp(((WordCount *)a)->word, ((WordCount *)b)->word);
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    WordCount words[MAX_NUM_WORDS] = { {0} };
    int word_count = 0;

    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%99s", buffer) == 1) {
        to_lowercase(buffer);

        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(buffer, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        
        if (!found && word_count < MAX_NUM_WORDS) {
            strcpy(words[word_count].word, buffer);
            words[word_count].count = 1;
            word_count++;
        }
    }

    fclose(file);

    // Sort words alphabetically
    qsort(words, word_count, sizeof(WordCount), compare);

    // Print word counts
    printf("Word Frequency Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}