//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 1000

// Struct for each word in the database
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

// Struct for the database
typedef struct {
    int numWords;
    Word words[MAX_NUM_WORDS];
} Database;

// Function to initialize the database
void initDatabase(Database *db) {
    db->numWords = 0;
    memset(db->words, 0, sizeof(Word) * MAX_NUM_WORDS);
}

// Function to add a word to the database
void addWord(Database *db, char *word) {
    int i;
    for (i = 0; i < db->numWords; i++) {
        if (strcmp(db->words[i].word, word) == 0) {
            // Word already exists, just increment frequency
            db->words[i].frequency++;
            return;
        }
    }
    // Word doesn't exist, add it
    strcpy(db->words[db->numWords].word, word);
    db->words[db->numWords].frequency = 1;
    db->numWords++;
}

// Function to search for a word in the database
int searchWord(Database *db, char *word) {
    int i;
    for (i = 0; i < db->numWords; i++) {
        if (strcmp(db->words[i].word, word) == 0) {
            // Word found, return frequency
            return db->words[i].frequency;
        }
    }
    // Word not found, return 0
    return 0;
}

// Function to print the database
void printDatabase(Database *db) {
    int i;
    for (i = 0; i < db->numWords; i++) {
        printf("%s: %d\n", db->words[i].word, db->words[i].frequency);
    }
}

int main() {
    Database db;
    initDatabase(&db);
    
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *token = strtok(word, ",.!?;:");
        while (token!= NULL) {
            addWord(&db, token);
            token = strtok(NULL, ",.!?;:");
        }
    }
    
    printf("Database:\n");
    printDatabase(&db);
    
    return 0;
}