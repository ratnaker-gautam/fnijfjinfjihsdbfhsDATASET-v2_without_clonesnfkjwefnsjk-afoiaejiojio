//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void InitWordCounts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
        memset(word_counts[i].word, 0, MAX_WORD_LEN);
    }
}

int CompareWord(const char *word1, const char *word2) {
    int len1 = strlen(word1);
    int len2 = strlen(word2);
    int min_len = len1 < len2? len1 : len2;

    for (int i = 0; i < min_len; i++) {
        if (tolower(word1[i])!= tolower(word2[i])) {
            return 1;
        }
    }

    return 0;
}

void AddWord(WordCount *word_counts, const char *word) {
    int index = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (CompareWord(word_counts[i].word, word) == 0) {
            index = i;
            break;
        }
    }

    if (index == MAX_WORDS) {
        printf("Error: Too many words!\n");
        return;
    }

    strcpy(word_counts[index].word, word);
    word_counts[index].count++;
}

void PrintWordCounts(WordCount *word_counts) {
    printf("Word Counts:\n");

    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char line[1000];
    WordCount word_counts[MAX_WORDS];

    InitWordCounts(word_counts);

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *word = strtok(line, ",.?!");

        while (word!= NULL) {
            AddWord(word_counts, word);
            word = strtok(NULL, ",.?!");
        }
    }

    PrintWordCounts(word_counts);

    return 0;
}