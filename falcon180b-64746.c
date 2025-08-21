//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    WordFrequency frequency_table[MAX_WORD_COUNT];
    int frequency_count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            int word_index = 0;
            for (int i = 0; i < frequency_count; i++) {
                if (strcmp(frequency_table[i].word, word) == 0) {
                    frequency_table[i].count++;
                    word_index = i;
                    break;
                }
            }

            if (word_index == 0) {
                strcpy(frequency_table[frequency_count].word, word);
                frequency_table[frequency_count].count = 1;
                frequency_count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (int i = 0; i < frequency_count; i++) {
        printf("%s\t%d\n", frequency_table[i].word, frequency_table[i].count);
    }

    return 0;
}