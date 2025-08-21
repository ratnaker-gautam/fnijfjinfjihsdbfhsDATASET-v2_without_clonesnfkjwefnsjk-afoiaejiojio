//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void InitializeWords(struct Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
    }
}

void AddWord(struct Word words[], char word[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    strcpy(words[MAX_WORDS - 1].word, word);
    words[MAX_WORDS - 1].frequency++;
}

void PrintWords(struct Word words[]) {
    int i;
    printf("Word\tFrequency\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s\t%d\n", words[i].word, words[i].frequency);
        }
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];

    InitializeWords(words);
    while (1) {
        printf("Enter a word or type 'exit' to quit:\n");
        scanf("%s", word);
        if (strcmp(word, "exit") == 0) {
            break;
        }
        AddWord(words, word);
    }
    PrintWords(words);

    return 0;
}