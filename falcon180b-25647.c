//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>

#define MAX_WORDS 100
#define MAX_LENGTH 100

typedef struct {
    char word[MAX_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int size;
} WordIndex;

typedef struct {
    char filename[MAX_LENGTH];
    WordIndex index;
} Database;

int compare(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

void createIndex(Database* db) {
    FILE* file = fopen(db->filename, "r");
    char line[MAX_LENGTH];
    char* word = strtok(line, " ");
    while(word!= NULL) {
        WordCount* count = (WordCount*)malloc(sizeof(WordCount));
        strcpy(count->word, word);
        count->count = 1;
        db->index.words[db->index.size++] = *count;
        word = strtok(NULL, " ");
    }
    qsort(db->index.words, db->index.size, sizeof(WordCount), compare);
    fclose(file);
}

void searchIndex(Database* db, char* keyword) {
    WordCount* word = bsearch(keyword, db->index.words, db->index.size, sizeof(WordCount), compare);
    if(word == NULL) {
        printf("No results found.\n");
    } else {
        printf("Found %s: %d times\n", word->word, word->count);
    }
}

int main() {
    Database db;
    strcpy(db.filename, "example.txt");
    createIndex(&db);
    char keyword[MAX_LENGTH];
    printf("Enter a keyword to search:\n");
    scanf("%s", keyword);
    searchIndex(&db, keyword);
    return 0;
}