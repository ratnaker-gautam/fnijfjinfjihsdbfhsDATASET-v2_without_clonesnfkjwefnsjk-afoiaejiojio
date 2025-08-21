//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_words(char* filename, Word* words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            int found = 0;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    found = 1;
                    words[i].count++;
                    break;
                }
            }
            if (!found) {
                strcpy(words[MAX_WORDS-1].word, word);
                words[MAX_WORDS-1].count = 1;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);
}

void print_words(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Word words[MAX_WORDS];
    read_words(argv[1], words);
    print_words(words);

    return 0;
}