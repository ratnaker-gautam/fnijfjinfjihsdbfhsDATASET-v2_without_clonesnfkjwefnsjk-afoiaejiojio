//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
    int length;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Document;

void initDocument(Document *doc) {
    doc->numWords = 0;
}

void addWord(Document *doc, char *word) {
    Word *w = &doc->words[doc->numWords];
    strncpy(w->word, word, WORD_LENGTH);
    w->frequency = 1;
    w->length = strlen(word);
    doc->numWords++;
}

void printDocument(Document *doc) {
    for (int i = 0; i < doc->numWords; i++) {
        printf("%s %d\n", doc->words[i].word, doc->words[i].frequency);
    }
}

int main() {
    Document doc;
    initDocument(&doc);
    char word[WORD_LENGTH];

    while (fgets(word, WORD_LENGTH, stdin)!= NULL) {
        char *token = strtok(word, " ");
        while (token!= NULL) {
            addWord(&doc, token);
            token = strtok(NULL, " ");
        }
    }

    printDocument(&doc);

    return 0;
}