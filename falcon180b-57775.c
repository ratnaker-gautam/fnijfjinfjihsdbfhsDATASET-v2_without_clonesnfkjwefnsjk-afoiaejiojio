//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} WordCountTable;

void initWordCountTable(WordCountTable *table) {
    table->numWords = 0;
}

void addWordToTable(WordCountTable *table, const char *word) {
    if (table->numWords >= MAX_WORDS) {
        printf("Error: word count table is full\n");
        return;
    }

    int i;
    for (i = 0; i < table->numWords; i++) {
        if (strcmp(table->words[i].word, word) == 0) {
            table->words[i].count++;
            return;
        }
    }

    table->words[table->numWords].count = 1;
    strcpy(table->words[table->numWords].word, word);
    table->numWords++;
}

int isSpam(const char *text, WordCountTable *table, int threshold) {
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;

    while ((wordCount < MAX_WORDS) && (fscanf(text, "%s", word)!= EOF)) {
        if (isalpha(word[0])) {
            addWordToTable(table, word);
        }
        wordCount++;
    }

    int spamCount = 0;
    for (int i = 0; i < table->numWords; i++) {
        if (table->words[i].count >= threshold) {
            spamCount++;
        }
    }

    return (spamCount > 0);
}

int main() {
    char text[10000];
    printf("Enter text to be analyzed: ");
    fgets(text, sizeof(text), stdin);

    WordCountTable table;
    initWordCountTable(&table);

    int isSpamResult = isSpam(text, &table, 3);

    if (isSpamResult) {
        printf("The text is spam.\n");
    } else {
        printf("The text is not spam.\n");
    }

    return 0;
}