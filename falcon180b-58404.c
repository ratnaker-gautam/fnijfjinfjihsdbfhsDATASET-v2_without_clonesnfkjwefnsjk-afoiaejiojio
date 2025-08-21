//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char* name;
    int count;
} WordFrequency;

void print_word_frequency(WordFrequency* freq_table, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (freq_table[i].count > 0) {
            printf("%s: %d\n", freq_table[i].name, freq_table[i].count);
        }
    }
}

int compare_strings(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    char* token;
    WordFrequency freq_table[26]; // assuming max 26 unique words
    int num_words = 0;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (num_words >= 26) {
                break;
            }
            freq_table[num_words].name = strdup(token);
            freq_table[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    qsort(freq_table, num_words, sizeof(WordFrequency), compare_strings);

    print_word_frequency(freq_table, num_words);

    return 0;
}