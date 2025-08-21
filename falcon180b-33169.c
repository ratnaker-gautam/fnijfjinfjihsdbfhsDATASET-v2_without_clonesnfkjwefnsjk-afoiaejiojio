//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct Index {
    struct Word *words[MAX_NUM_WORDS];
    int num_words;
};

int compareWords(const void *a, const void *b) {
    int cmp = strcmp(((struct Word *)a)->word, ((struct Word *)b)->word);
    if (cmp == 0) {
        return (((struct Word *)a)->count - ((struct Word *)b)->count);
    }
    return cmp;
}

void addWord(struct Index *index, char *word, int count) {
    struct Word *newWord = (struct Word *)malloc(sizeof(struct Word));
    strcpy(newWord->word, word);
    newWord->count = count;
    qsort(index->words, index->num_words, sizeof(struct Word *), compareWords);
    for (int i = 0; i < index->num_words; i++) {
        if (strcmp(index->words[i]->word, word) == 0) {
            index->words[i]->count += count;
            free(newWord);
            return;
        }
    }
    index->words[index->num_words++] = newWord;
}

void printWords(struct Index *index) {
    for (int i = 0; i < index->num_words; i++) {
        printf("%s: %d\n", index->words[i]->word, index->words[i]->count);
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    struct Index index = {0};
    FILE *file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            addWord(&index, word, 1);
            word = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    printWords(&index);
    return 0;
}