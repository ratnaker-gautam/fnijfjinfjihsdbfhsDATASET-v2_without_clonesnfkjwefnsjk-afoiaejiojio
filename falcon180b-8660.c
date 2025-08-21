//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE* file, WordFrequency* word_frequencies) {
    char word[MAX_WORD_LENGTH];
    char line[MAX_WORD_LENGTH];
    int count = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word_start = strtok(line, ",.?!;:");
        while (word_start!= NULL) {
            strcpy(word, word_start);
            word_start = strtok(NULL, ",.?!;:");

            if (strlen(word) > 0) {
                for (int i = 0; i < count; i++) {
                    if (strcmp(word, word_frequencies[i].word) == 0) {
                        word_frequencies[i].count++;
                        break;
                    }
                }

                if (count < MAX_WORDS) {
                    strcpy(word_frequencies[count].word, word);
                    word_frequencies[count].count = 1;
                    count++;
                }
            }
        }
    }
}

void sort_word_frequencies(WordFrequency* word_frequencies, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (word_frequencies[j].count > word_frequencies[i].count) {
                WordFrequency temp = word_frequencies[i];
                word_frequencies[i] = word_frequencies[j];
                word_frequencies[j] = temp;
            }
        }
    }
}

void print_word_frequencies(WordFrequency* word_frequencies, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }
}

int main() {
    FILE* file;
    WordFrequency word_frequencies[MAX_WORDS];
    int count = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, word_frequencies);
    fclose(file);

    sort_word_frequencies(word_frequencies, count);
    print_word_frequencies(word_frequencies, count);

    return 0;
}