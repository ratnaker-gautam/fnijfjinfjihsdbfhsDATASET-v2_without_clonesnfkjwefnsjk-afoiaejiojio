//Falcon-180B DATASET v1.0 Category: Data mining ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_data(FILE *fp, WordCount *word_counts) {
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int i = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *p = strtok(line, " \n\t\r\f\v\b");
        while (p!= NULL) {
            strcpy(word, p);
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            int index = hash(word);
            word_counts[index].count++;
            p = strtok(NULL, " \n\t\r\f\v\b");
        }
    }
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORD_LEN;
}

void print_word_count(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORD_LEN; i++) {
        if (word_counts[i].count > 0) {
            printf("%s : %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordCount word_counts[MAX_WORD_LEN];
    memset(word_counts, 0, sizeof(word_counts));

    read_data(fp, word_counts);

    fclose(fp);

    printf("Word Count:\n");
    print_word_count(word_counts);

    return 0;
}