//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordIndex {
    char word[MAX_WORD_LENGTH];
    int index;
};

struct Document {
    char text[MAX_WORDS * MAX_WORD_LENGTH];
    int numWords;
    struct WordIndex words[MAX_WORDS];
};

void addWord(struct Document *doc, char *word) {
    int i;
    for (i = 0; i < doc->numWords; i++) {
        if (strcmp(doc->words[i].word, word) == 0) {
            // Word already exists, update index
            doc->words[i].index = doc->numWords;
            return;
        }
    }
    // Add new word
    strcpy(doc->words[i].word, word);
    doc->words[i].index = doc->numWords;
    doc->numWords++;
}

void tokenize(char *text, struct WordIndex *words) {
    char *token;
    int i = 0;
    while ((token = strtok(text, " "))!= NULL) {
        strcpy(words[i].word, token);
        words[i].index = i;
        i++;
    }
}

void buildIndex(struct Document *doc) {
    int i;
    for (i = 0; i < doc->numWords; i++) {
        tokenize(doc->text, &(doc->words[i]));
    }
}

int search(struct Document *doc, char *query) {
    int i;
    for (i = 0; i < doc->numWords; i++) {
        if (strcmp(doc->words[i].word, query) == 0) {
            return doc->words[i].index;
        }
    }
    return -1;
}

int main() {
    struct Document doc;
    strcpy(doc.text, "The quick brown fox jumps over the lazy dog");
    doc.numWords = 0;
    addWord(&doc, "quick");
    addWord(&doc, "brown");
    addWord(&doc, "fox");
    addWord(&doc, "jumps");
    addWord(&doc, "over");
    addWord(&doc, "lazy");
    addWord(&doc, "dog");
    buildIndex(&doc);

    int index = search(&doc, "jumps");
    if (index!= -1) {
        printf("Found '%s' at index %d\n", "jumps", index);
    } else {
        printf("'%s' not found\n", "jumps");
    }

    return 0;
}