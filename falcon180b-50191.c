//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, num_words = 0;
    struct word_frequency frequency_table[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while ((j = strcspn(line, ",.!?;:\"'"))!= 0) {
            strncpy(word, line, j);
            word[j] = '\0';
            if (strlen(word) > 0) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words in input.\n");
                    return 1;
                }
                strcpy(frequency_table[num_words].word, word);
                frequency_table[num_words].frequency = 1;
                num_words++;
            }
            i = j + 1;
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", frequency_table[i].word, frequency_table[i].frequency);
    }

    return 0;
}