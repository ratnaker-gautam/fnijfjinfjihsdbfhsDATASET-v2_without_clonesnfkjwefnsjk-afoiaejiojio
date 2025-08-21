//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS][50];
    int count[MAX_WORDS];
} WordFrequency;

void initializeFrequency(WordFrequency *frequency) {
    for (int i = 0; i < MAX_WORDS; i++) {
        frequency->count[i] = 0;
        strcpy(frequency->word[i], "");
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printFrequency(WordFrequency *frequency) {
    qsort(frequency->word, MAX_WORDS, sizeof(char *), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (frequency->count[i] > 0) {
            printf("%s: %d\n", frequency->word[i], frequency->count[i]);
        }
    }
}

int main() {
    FILE *file;
    char line[100];
    char word[50];
    WordFrequency frequency;

    initializeFrequency(&frequency);

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            strcat(word, " ");

            if (frequency.count[hash(word)] == 0) {
                strcpy(frequency.word[frequency.count[hash(word)]++], word);
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printFrequency(&frequency);

    return 0;
}

int hash(char *word) {
    int sum = 0;

    for (int i = 0; i < strlen(word); i++) {
        sum += word[i];
    }

    return sum % MAX_WORDS;
}