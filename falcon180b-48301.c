//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *filename) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (i < MAX_WORD_LENGTH - 1) {
                filename[i++] = tolower(ch);
            }
        } else {
            filename[i] = '\0';
            i = 0;
        }
    }
}

void count_words(char *filename, WordFrequency *word_frequency, int num_words) {
    FILE *file;
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (i < MAX_WORD_LENGTH - 1) {
                filename[i++] = tolower(ch);
            }
        } else if (i > 0) {
            filename[i] = '\0';
            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(filename, word_frequency[j].word) == 0) {
                    word_frequency[j].frequency++;
                    break;
                }
            }
            if (j == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Max number of words reached\n");
                    exit(1);
                }
                strcpy(word_frequency[num_words].word, filename);
                word_frequency[num_words].frequency = 1;
                num_words++;
            }
            i = 0;
        }
    }
    fclose(file);
}

void display_word_frequency(WordFrequency *word_frequency, int num_words) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    char filename[MAX_WORD_LENGTH];
    read_file(stdin, filename);
    int num_words = 0;
    WordFrequency word_frequency[MAX_WORDS];
    count_words(filename, word_frequency, num_words);
    display_word_frequency(word_frequency, num_words);
    return 0;
}