//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(char* filename, WordFrequency* word_frequencies) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char* line = NULL;
    size_t line_size = 0;
    ssize_t read;

    while ((read = getline(&line, &line_size, file))!= -1) {
        char* word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (word_frequencies[i].word[0] == '\0') {
                    strcpy(word_frequencies[i].word, word);
                    word_frequencies[i].frequency = 1;
                    break;
                } else if (strcmp(word_frequencies[i].word, word) == 0) {
                    word_frequencies[i].frequency++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                printf("Ignoring word \"%s\" because maximum number of words (%d) reached.\n", word, MAX_WORDS);
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);
}

void print_word_frequencies(WordFrequency* word_frequencies) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequencies[i].word[0]!= '\0') {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    read_file(argv[1], word_frequencies);
    print_word_frequencies(word_frequencies);

    return 0;
}