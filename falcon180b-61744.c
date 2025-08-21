//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000
#define MAX_NUM_INDEXES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int index;
} Word;

typedef struct {
    Word words[MAX_NUM_WORDS];
    int numWords;
} Document;

typedef struct {
    Document documents[MAX_NUM_INDEXES];
    int numDocuments;
} Index;

void initIndex(Index* index) {
    index->numDocuments = 0;
}

int addDocument(Index* index, char* text) {
    int i, j, k;
    char* word;
    Word* currWord;
    Document* currDoc;

    if (index->numDocuments >= MAX_NUM_INDEXES) {
        return -1;
    }

    currDoc = &index->documents[index->numDocuments];
    currDoc->numWords = 0;

    word = strtok(text, " \t\r\n\f\v.,!?;:");
    while (word!= NULL) {
        i = 0;
        while (i < strlen(word) && isalpha(word[i])) {
            word[i] = tolower(word[i]);
            i++;
        }
        if (i > 0) {
            currWord = &currDoc->words[currDoc->numWords];
            strncpy(currWord->word, word, MAX_WORD_LENGTH);
            currWord->index = index->numDocuments;
            currDoc->numWords++;
        }
        word = strtok(NULL, " \t\r\n\f\v.,!?;:");
    }

    index->numDocuments++;
    return 0;
}

int searchIndex(Index* index, char* query) {
    int i, j, k;
    char* word;
    Word* currWord;
    Document* currDoc;

    word = strtok(query, " \t\r\n\f\v.,!?;:");
    while (word!= NULL) {
        i = 0;
        while (i < strlen(word) && isalpha(word[i])) {
            word[i] = tolower(word[i]);
            i++;
        }
        if (i > 0) {
            currWord = &index->documents[0].words[0];
            for (j = 0; j < index->numDocuments; j++) {
                currDoc = &index->documents[j];
                for (k = 0; k < currDoc->numWords; k++) {
                    if (strcmp(currWord->word, currDoc->words[k].word) == 0) {
                        printf("%s\n", currDoc->words[k].word);
                    }
                }
            }
        }
        word = strtok(NULL, " \t\r\n\f\v.,!?;:");
    }

    return 0;
}

int main() {
    Index index;
    initIndex(&index);

    addDocument(&index, "This is a sample text document. It contains various words and phrases.");
    addDocument(&index, "Another document with different content. This one has numbers 123 and 456.");

    searchIndex(&index, "sample");
    searchIndex(&index, "content");
    searchIndex(&index, "numbers");

    return 0;
}