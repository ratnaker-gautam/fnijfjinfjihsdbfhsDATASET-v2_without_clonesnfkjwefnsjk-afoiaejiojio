//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            buffer[index] = tolower(ch);
            index++;
        } else {
            buffer[index] = '\0';
            index = 0;
        }
    }

    buffer[index] = '\0';
}

int compare_words(const void *a, const void *b) {
    const WordFrequency *w1 = a;
    const WordFrequency *w2 = b;

    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *file;
    char buffer[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (num_words < MAX_WORDS && fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        read_file(file, buffer, MAX_WORD_LENGTH);

        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, buffer) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == num_words) {
            strcpy(words[num_words].word, buffer);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(WordFrequency), compare_words);

    printf("Word\tFrequency\n");

    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}