//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_DATA_SIZE 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_DATA 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char data[MAX_DATA_SIZE];
} Entry;

Entry database[MAX_NUM_DATA];
int numEntries;

void insertEntry(char *key, char *data) {
    Entry newEntry;
    strcpy(newEntry.key, key);
    strcpy(newEntry.data, data);
    database[numEntries++] = newEntry;
}

void printEntry(int index) {
    printf("Key: %s\nData: %s\n", database[index].key, database[index].data);
}

void searchEntry(char *key) {
    int i;
    for(i=0; i<numEntries; i++) {
        if(strcmp(key, database[i].key) == 0) {
            printEntry(i);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    int i;
    for(i=0; i<MAX_NUM_DATA; i++) {
        strcpy(database[i].key, "");
        strcpy(database[i].data, "");
    }
    numEntries = 0;
    
    insertEntry("Name", "John");
    insertEntry("Age", "25");
    insertEntry("Gender", "Male");
    
    printEntry(0);
    searchEntry("Name");
    searchEntry("Age");
    searchEntry("Gender");
    
    return 0;
}