//Falcon-180B DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOCABULARY 10000
#define MAX_DOCUMENTS 1000
#define MAX_WORDS_PER_DOCUMENT 100
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Term;

typedef struct {
    Term terms[MAX_VOCABULARY];
    int num_terms;
} Vocabulary;

typedef struct {
    Term terms[MAX_WORDS_PER_DOCUMENT];
    int num_terms;
} Document;

void initVocabulary(Vocabulary *vocabulary) {
    vocabulary->num_terms = 0;
}

int addTerm(Vocabulary *vocabulary, const char *word) {
    int i;

    for (i = 0; i < vocabulary->num_terms; i++) {
        if (strcmp(word, vocabulary->terms[i].word) == 0) {
            vocabulary->terms[i].frequency++;
            return i;
        }
    }

    if (vocabulary->num_terms >= MAX_VOCABULARY) {
        printf("Error: Vocabulary is full\n");
        exit(1);
    }

    strcpy(vocabulary->terms[vocabulary->num_terms].word, word);
    vocabulary->terms[vocabulary->num_terms].frequency = 1;
    vocabulary->num_terms++;

    return vocabulary->num_terms - 1;
}

void printVocabulary(const Vocabulary *vocabulary) {
    int i;

    for (i = 0; i < vocabulary->num_terms; i++) {
        printf("%s: %d\n", vocabulary->terms[i].word, vocabulary->terms[i].frequency);
    }
}

void initDocument(Document *document) {
    document->num_terms = 0;
}

int addWord(Document *document, const char *word) {
    int i;

    for (i = 0; i < document->num_terms; i++) {
        if (strcmp(word, document->terms[i].word) == 0) {
            document->terms[i].frequency++;
            return i;
        }
    }

    if (document->num_terms >= MAX_WORDS_PER_DOCUMENT) {
        printf("Error: Document is full\n");
        exit(1);
    }

    strcpy(document->terms[document->num_terms].word, word);
    document->terms[document->num_terms].frequency = 1;
    document->num_terms++;

    return document->num_terms - 1;
}

void printDocument(const Document *document) {
    int i;

    for (i = 0; i < document->num_terms; i++) {
        printf("%s: %d\n", document->terms[i].word, document->terms[i].frequency);
    }
}

int main() {
    Vocabulary vocabulary;
    Document document;

    initVocabulary(&vocabulary);
    initDocument(&document);

    char filename[MAX_WORD_LENGTH];
    printf("Enter the name of the text file: ");
    scanf("%s", filename);

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: Cannot open file\n");
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int term_index = addTerm(&vocabulary, word);
        addWord(&document, word);
    }

    fclose(file);

    printVocabulary(&vocabulary);
    printDocument(&document);

    return 0;
}