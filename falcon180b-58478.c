//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} Document;

void initDocument(Document* doc) {
    doc->numWords = 0;
}

int addWord(Document* doc, char* word) {
    WordFrequency* wf = NULL;
    for (int i = 0; i < doc->numWords; i++) {
        if (strcmp(doc->words[i].word, word) == 0) {
            wf = &doc->words[i];
            break;
        }
    }
    if (wf == NULL) {
        if (doc->numWords >= MAX_WORDS) {
            printf("Error: Document has reached maximum number of words.\n");
            return -1;
        }
        strcpy(doc->words[doc->numWords].word, word);
        doc->numWords++;
        wf = &doc->words[doc->numWords - 1];
    }
    wf->count++;
    return 0;
}

int main() {
    char filename[MAX_WORD_LENGTH];
    printf("Enter filename: ");
    scanf("%s", filename);

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    Document doc;
    initDocument(&doc);

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        addWord(&doc, word);
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < doc.numWords; i++) {
        printf("%s: %d\n", doc.words[i].word, doc.words[i].count);
    }

    return 0;
}