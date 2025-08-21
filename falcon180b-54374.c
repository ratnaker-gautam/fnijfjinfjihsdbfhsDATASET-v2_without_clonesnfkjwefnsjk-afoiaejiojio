//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int docID[MAX_WORDS];
    int numDocs;
} WordIndex;

typedef struct {
    char filename[MAX_WORD_LEN];
    int docID;
} DocIndex;

typedef struct {
    WordIndex words;
    DocIndex docs;
} Database;

void createDatabase(Database* db) {
    db->words.numDocs = 0;
    db->docs.docID = 0;
}

void addWord(Database* db, char* word) {
    int i;
    for (i = 0; i < db->words.numDocs; i++) {
        if (strcmp(db->words.word[i], word) == 0) {
            db->words.docID[i] = db->docs.docID;
            return;
        }
    }
    strcpy(db->words.word[db->words.numDocs], word);
    db->words.docID[db->words.numDocs] = db->docs.docID;
    db->words.numDocs++;
}

void addDoc(Database* db, char* filename) {
    db->docs.filename[db->docs.docID] = filename;
    db->docs.docID++;
}

void printDatabase(Database* db) {
    int i, j;
    printf("Words:\n");
    for (i = 0; i < db->words.numDocs; i++) {
        printf("%s (%d)\n", db->words.word[i], db->words.docID[i]);
    }
    printf("\nDocuments:\n");
    for (i = 0; i < db->docs.docID; i++) {
        printf("%s\n", db->docs.filename[i]);
    }
}

int main() {
    Database db;
    createDatabase(&db);
    addDoc(&db, "cyberpunk.txt");
    addWord(&db, "cyberpunk");
    addWord(&db, "database");
    addWord(&db, "indexing");
    printDatabase(&db);
    return 0;
}