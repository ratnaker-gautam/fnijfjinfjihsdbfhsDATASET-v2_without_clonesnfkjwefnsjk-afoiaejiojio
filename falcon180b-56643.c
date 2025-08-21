//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int size;
} Index;

int compare_keys(const void *a, const void *b) {
    Record *record_a = (Record *) a;
    Record *record_b = (Record *) b;
    return strcmp(record_a->key, record_b->key);
}

int main() {
    Index index;
    index.size = 0;

    Record record;
    while (1) {
        printf("Enter key (or 'exit' to quit): ");
        scanf("%s", record.key);
        if (strcmp(record.key, "exit") == 0) {
            break;
        }
        printf("Enter value: ");
        scanf("%s", record.value);

        if (index.size >= MAX_INDEX_SIZE) {
            printf("Index is full, can't add more records.\n");
            continue;
        }

        int i;
        for (i = 0; i < index.size; i++) {
            if (strcmp(index.records[i].key, record.key) == 0) {
                printf("Key already exists, updating value.\n");
                strcpy(index.records[i].value, record.value);
                break;
            }
        }
        if (i == index.size) {
            strcpy(index.records[index.size].key, record.key);
            strcpy(index.records[index.size].value, record.value);
            index.size++;
        }
    }

    printf("Enter key to search: ");
    scanf("%s", record.key);
    int result = bsearch(&record, index.records, index.size, sizeof(Record), compare_keys);

    if (result == -1) {
        printf("Key not found.\n");
    } else {
        printf("Value: %s\n", index.records[result].value);
    }

    return 0;
}