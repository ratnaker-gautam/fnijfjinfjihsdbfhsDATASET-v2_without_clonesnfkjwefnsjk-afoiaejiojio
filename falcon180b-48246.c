//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE* file, Word* words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                if (strcmp(word, "cat") == 0) {
                    printf("MEOW!\n");
                }
                if (strcmp(word, "dog") == 0) {
                    printf("WOOF!\n");
                }
                if (strcmp(word, "bird") == 0) {
                    printf("CHIRP!\n");
                }
                if (strcmp(word, "fish") == 0) {
                    printf("BLUB!\n");
                }
                strcpy(words[i].word, word);
                words[i].count = 1;
            }
            word = strtok(NULL, " ");
        }
    }
}

void print_words(Word* words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    Word words[MAX_WORDS];
    read_file(file, words);
    fclose(file);
    print_words(words);
    return 0;
}