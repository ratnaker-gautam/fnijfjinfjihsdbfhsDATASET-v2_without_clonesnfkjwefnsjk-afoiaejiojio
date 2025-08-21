//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TABLE_SIZE 101
#define MAX_KEY_LENGTH 50
#define MAX_DATA_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
} Record;

unsigned long hash(char *str) {
    unsigned long hash = 0;
    while (*str) {
        hash = ((hash << 5) + hash) + *str;
        str++;
    }
    return hash % TABLE_SIZE;
}

struct HashTable {
    Record data[TABLE_SIZE];
};

void InitHashTable(struct HashTable *ht) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        ht->data[i].key[0] = '\0';
    }
}

void InsertRecord(struct HashTable *ht, char *key, char *data) {
    unsigned long index = hash(key);
    strcpy(ht->data[index].key, key);
    strcpy(ht->data[index].data, data);
}

Record *SearchRecord(struct HashTable *ht, char *key) {
    unsigned long index = hash(key);
    if (strcmp(ht->data[index].key, key) == 0) {
        return &ht->data[index];
    }
    return NULL;
}

void LoadDataFile(struct HashTable *ht, char *filename) {
    FILE *fp;
    char line[MAX_KEY_LENGTH + MAX_DATA_LENGTH + 2]; // plus 2 for \n and \0
    char *token;
    Record record;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%s %s", record.key, record.data);
        InsertRecord(ht, record.key, record.data);
    }

    fclose(fp);
}

int main() {
    struct HashTable ht;
    InitHashTable(&ht);

    char filename[] = "data.txt";
    LoadDataFile(&ht, filename);

    Record *record;
    char key[] = "apple";

    record = SearchRecord(&ht, key);
    if (record != NULL) {
        printf("Key: %s, Data: %s\n", record->key, record->data);
    } else {
        printf("Key not found.\n");
    }

    return 0;
}