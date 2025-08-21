//Falcon-180B DATASET v1.0 Category: Data mining ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(char *filename, Word *words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.;:!?");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long and will be truncated\n", word);
                len = MAX_WORD_LENGTH;
            }
            strncpy(words[hash_word(word)].word, word, len);
            words[hash_word(word)].count++;
            word = strtok(NULL, ",.;:!?");
        }
    }

    fclose(file);
}

int hash_word(char *word) {
    int hash = 0;
    int i = 0;
    while (word[i]!= '\0') {
        hash += tolower(word[i]);
        i++;
    }
    return hash % MAX_WORDS;
}

void print_word_counts(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    read_file(argv[1], words);

    printf("Word counts:\n");
    print_word_counts(words);

    return 0;
}