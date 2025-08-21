//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

typedef struct {
    char filename[100];
    int num_words;
    WordCount words[MAX_NUM_WORDS];
} Document;

void read_document(char *filename, Document *doc) {
    FILE *fp;
    char line[1000];
    char *word;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, 1000, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (i >= MAX_NUM_WORDS) {
                printf("Error: Too many words in document\n");
                exit(1);
            }
            strcpy(doc->words[i].word, word);
            doc->words[i++].count = 1;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
    doc->num_words = i;
}

void index_document(Document *doc) {
    int i;
    for (i = 0; i < doc->num_words; i++) {
        char *word = doc->words[i].word;
        word[strcspn(word, "0123456789")] = '\0';
        int num_word = atoi(word);
        doc->words[i].word[strcspn(word, "0123456789")] = '\0';
        sprintf(doc->words[i].word, "%d", num_word);
        doc->words[i].count = 1;
    }
}

void search_index(Document *doc, char *query) {
    int i;
    for (i = 0; i < doc->num_words; i++) {
        if (strcmp(doc->words[i].word, query) == 0) {
            printf("Found %s in document\n", query);
        }
    }
}

int main() {
    Document doc;
    char filename[100];
    printf("Enter filename: ");
    scanf("%s", filename);

    read_document(filename, &doc);
    index_document(&doc);

    char query[MAX_WORD_SIZE];
    printf("Enter search query: ");
    scanf("%s", query);

    search_index(&doc, query);

    return 0;
}