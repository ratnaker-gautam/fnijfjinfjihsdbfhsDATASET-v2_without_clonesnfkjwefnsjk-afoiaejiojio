//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_QUERY_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} TextDatabase;

void initializeDatabase(TextDatabase* db) {
    db->numWords = 0;
}

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void addWord(TextDatabase* db, char* word) {
    if (db->numWords >= MAX_WORDS) {
        printf("Error: database is full.\n");
        return;
    }
    WordFrequency* newWord = &db->words[db->numWords];
    strcpy(newWord->word, word);
    newWord->frequency = 1;
    db->numWords++;
}

void printDatabase(TextDatabase* db) {
    qsort(db->words, db->numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < db->numWords; i++) {
        printf("%s: %d\n", db->words[i].word, db->words[i].frequency);
    }
}

void searchDatabase(TextDatabase* db, char* query) {
    char* token = strtok(query, " ");
    while (token!= NULL) {
        WordFrequency* word = NULL;
        for (int i = 0; i < db->numWords; i++) {
            if (strcmp(db->words[i].word, token) == 0) {
                word = &db->words[i];
                break;
            }
        }
        if (word == NULL) {
            printf("Error: word not found.\n");
        } else {
            printf("%s: %d\n", word->word, word->frequency);
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    TextDatabase db;
    initializeDatabase(&db);
    char input[MAX_QUERY_LENGTH];
    while (fgets(input, MAX_QUERY_LENGTH, stdin)!= NULL) {
        if (input[0] == 'a') {
            char* word = strtok(input, " ");
            addWord(&db, word);
        } else if (input[0] == 'p') {
            printDatabase(&db);
        } else if (input[0] =='s') {
            char* query = strtok(input, " ");
            searchDatabase(&db, query);
        }
    }
    return 0;
}