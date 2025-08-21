//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void read_words(FILE *file, Word *words, int *num_words) {
    char line[MAX_LINE_LENGTH];
    int i = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int j = 0;
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL && j < MAX_WORD_LENGTH) {
            strcpy(words[i].word, word);
            words[i].length = strlen(word);
            i++;
            j++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    *num_words = i;
}

void write_words(Word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Word words[100];
    int num_words = 0;

    read_words(file, words, &num_words);

    qsort(words, num_words, sizeof(Word), compare);

    write_words(words, num_words);

    fclose(file);

    return 0;
}