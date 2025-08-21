//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    int count;
    Record records[MAX_KEY_SIZE];
} Index;

void createIndex(Index *index, char *filename) {
    FILE *fp = fopen(filename, "r");
    if(fp == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    char line[MAX_VALUE_SIZE];
    while(fgets(line, MAX_VALUE_SIZE, fp)!= NULL) {
        char *key = strtok(line, " ");
        char *value = strtok(NULL, " ");

        int i;
        for(i = 0; i < index->count; i++) {
            if(strcmp(key, index->records[i].key) == 0) {
                break;
            }
        }

        if(i == index->count) {
            strcpy(index->records[index->count].key, key);
            strcpy(index->records[index->count].value, value);
            index->count++;
        }
    }

    fclose(fp);
}

void searchIndex(Index *index, char *key) {
    int i;
    for(i = 0; i < index->count; i++) {
        if(strcmp(key, index->records[i].key) == 0) {
            printf("Value: %s\n", index->records[i].value);
            return;
        }
    }

    printf("Key not found\n");
}

int main() {
    Index index;
    index.count = 0;

    char filename[MAX_VALUE_SIZE];
    printf("Enter filename: ");
    scanf("%s", filename);

    createIndex(&index, filename);

    char key[MAX_KEY_SIZE];
    printf("Enter key to search: ");
    scanf("%s", key);

    searchIndex(&index, key);

    return 0;
}