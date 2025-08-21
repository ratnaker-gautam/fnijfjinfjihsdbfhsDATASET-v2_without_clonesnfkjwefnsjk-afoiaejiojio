//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

void read_file(FILE *file, WordFrequency *word_frequency_table) {
    char ch;
    char word[MAX_WORD_LEN];
    int word_len = 0;
    int i;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[word_len++] = tolower(ch);
        } else if (word_len > 0) {
            word[word_len] = '\0';
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word, word_frequency_table[i].word) == 0) {
                    word_frequency_table[i].frequency++;
                    break;
                }
            }
        }
        if (word_len == MAX_WORD_LEN) {
            word_len = 0;
        }
    }
}

void display_word_frequency(WordFrequency *word_frequency_table) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequency_table[i].frequency > 0) {
            printf("%s: %d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
        }
    }
}

int main() {
    FILE *file;
    WordFrequency word_frequency_table[MAX_WORDS];
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    memset(word_frequency_table, 0, sizeof(word_frequency_table));

    read_file(file, word_frequency_table);

    fclose(file);

    display_word_frequency(word_frequency_table);

    return 0;
}