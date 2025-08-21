//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int find_word(WordCount *wordList, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *wordList, int *wordCount, const char *word) {
    int index = find_word(wordList, *wordCount, word);
    if (index != -1) {
        wordList[index].count++;
    } else {
        strcpy(wordList[*wordCount].word, word);
        wordList[*wordCount].count = 1;
        (*wordCount)++;
    }
}

void process_text(FILE *file) {
    char line[MAX_LINE_LENGTH];
    WordCount wordList[MAX_WORDS];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " \n\t.,;:!?");
        while (word != NULL) {
            to_lowercase(word);
            add_word(wordList, &wordCount, word);
            word = strtok(NULL, " \n\t.,;:!?");
        }
    }

    // Print the word counts
    printf("Word Count Summary:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    process_text(file);
    fclose(file);
    return EXIT_SUCCESS;
}