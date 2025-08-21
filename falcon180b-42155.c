//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void load_words(FILE *file, Word *words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (int i = 0; i < strlen(word); i++) {
                word[i] = toupper(word[i]);
            }
            int index = 0;
            while (index < MAX_WORDS && strcmp(words[index].word, word)!= 0) {
                index++;
            }
            if (index == MAX_WORDS) {
                printf("Error: too many unique words.\n");
                exit(1);
            }
            if (strcmp(words[index].word, word) == 0) {
                words[index].count++;
            } else {
                strcpy(words[index].word, word);
                words[index].count = 1;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_count(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    Word words[MAX_WORDS];
    load_words(file, words);

    fclose(file);
    print_word_count(words);

    return 0;
}