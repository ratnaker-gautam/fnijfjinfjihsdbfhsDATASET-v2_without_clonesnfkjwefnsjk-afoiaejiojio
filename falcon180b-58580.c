//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void InitializeWords(WordCount *words) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void AddWord(WordCount *words, char *word) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[0].word, word);
    words[0].count = 1;
}

void PrintWords(WordCount *words) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: Please provide a filename as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];

    InitializeWords(words);

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *p = strtok(line, " \t\n\r\f\v,.?!;:");
        while (p!= NULL) {
            strcpy(word, p);
            Transform(word);
            AddWord(words, word);
            p = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(file);

    PrintWords(words);

    return 0;
}

void Transform(char *word) {
    int i = 0;
    while (word[i]!= '\0') {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
        i++;
    }
}