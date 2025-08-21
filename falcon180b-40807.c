//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    struct word_frequency frequency_table[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        frequency_table[i].frequency = 0;
    }

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i + j])) {
                    word[j] = tolower(line[i + j]);
                    j++;
                }
                word[j] = '\0';

                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(frequency_table[k].word, word) == 0) {
                        frequency_table[k].frequency++;
                        break;
                    }
                }

                if (k == MAX_WORDS) {
                    strcpy(frequency_table[i].word, word);
                    frequency_table[i].frequency++;
                    i++;
                }
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (frequency_table[i].frequency > 0) {
            printf("%s\t%d\n", frequency_table[i].word, frequency_table[i].frequency);
        }
    }

    return 0;
}