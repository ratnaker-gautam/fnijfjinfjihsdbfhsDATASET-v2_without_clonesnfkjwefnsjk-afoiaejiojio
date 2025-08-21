//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_DATA_LEN 1000
#define MAX_INDEX_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char data[MAX_DATA_LEN];
} Record;

typedef struct {
    char index_key[MAX_INDEX_LEN];
    int record_index;
} Index;

Record records[100];
Index indexes[100];
int num_records = 0;
int num_indexes = 0;

void add_record(char *key, char *data) {
    strcpy(records[num_records].key, key);
    strcpy(records[num_records].data, data);
    num_records++;
}

void add_index(char *key, int record_index) {
    strcpy(indexes[num_indexes].index_key, key);
    indexes[num_indexes].record_index = record_index;
    num_indexes++;
}

void search_index(char *key) {
    int i;
    for (i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].index_key, key) == 0) {
            printf("Record found at index %d\n", indexes[i].record_index);
            break;
        }
    }
}

int main() {
    add_record("John", "Doe");
    add_record("Jane", "Doe");
    add_index("John", 0);
    add_index("Jane", 1);
    search_index("John");
    search_index("Jane");
    search_index("Bob");
    return 0;
}