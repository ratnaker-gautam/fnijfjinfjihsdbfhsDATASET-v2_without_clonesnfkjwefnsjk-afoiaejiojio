//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void read_file(FILE* file, Word* words) {
    char line[MAX_WORD_LEN + 1];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                if (strcmp(word, "the") == 0) {
                    strcpy(words[i].word, "meow");
                } else if (strcmp(word, "a") == 0) {
                    strcpy(words[i].word, "meow");
                } else if (strcmp(word, "an") == 0) {
                    strcpy(words[i].word, "meow");
                } else {
                    strcpy(words[i].word, word);
                }
                words[i].count = 1;
            }
            word = strtok(NULL, " ");
        }
    }
}

void print_words(Word* words) {
    int i;
    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));
    read_file(file, words);
    fclose(file);
    print_words(words);
    return 0;
}