//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUM_WORDS 10000
#define MAX_DATABASE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

typedef struct {
    Word words[MAX_NUM_WORDS];
    int numWords;
} Database;

void initializeDatabase(Database* db) {
    db->numWords = 0;
}

int compareWords(const void* a, const void* b) {
    Word* wordA = (Word*)a;
    Word* wordB = (Word*)b;
    return strcmp(wordA->word, wordB->word);
}

Word* searchDatabase(Database* db, char* word) {
    Word* result = NULL;
    if (db->numWords > 0) {
        qsort(db->words, db->numWords, sizeof(Word), compareWords);
        int i = 0;
        while (i < db->numWords) {
            if (strcmp(db->words[i].word, word) == 0) {
                result = &db->words[i];
                break;
            }
            i++;
        }
    }
    return result;
}

void addWordToDatabase(Database* db, char* word) {
    if (db->numWords >= MAX_NUM_WORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    Word* result = searchDatabase(db, word);
    if (result!= NULL) {
        result->frequency++;
    } else {
        strcpy(db->words[db->numWords].word, word);
        db->words[db->numWords].frequency = 1;
        db->numWords++;
    }
}

int main() {
    Database db;
    initializeDatabase(&db);
    char word[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word: ");
        scanf("%s", word);
        if (strcmp(word, "exit") == 0) {
            break;
        }
        addWordToDatabase(&db, word);
    }
    return 0;
}