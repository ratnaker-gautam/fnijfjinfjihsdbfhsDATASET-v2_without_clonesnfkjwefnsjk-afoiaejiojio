//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

typedef struct {
    KeyValue *keys[MAX_NUM_KEYS];
    int numKeys;
} Database;

int compare_keys(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void add_key(Database *db, char *key, char *value) {
    KeyValue kv = {key, value};
    db->keys[db->numKeys++] = &kv;
    qsort(db->keys, db->numKeys, sizeof(void *), compare_keys);
}

void print_keys(Database *db) {
    for (int i = 0; i < db->numKeys; i++) {
        KeyValue *kv = db->keys[i];
        printf("%s -> %s\n", kv->key, kv->value);
    }
}

int main() {
    Database db = {0};
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];

    printf("Enter key-value pairs (enter 'done' when finished):\n");
    while (fgets(key, MAX_KEY_SIZE, stdin)!= NULL) {
        if (strcmp(key, "done") == 0) {
            break;
        }
        fgets(value, MAX_VALUE_SIZE, stdin);
        char *endptr;
        int len = strlen(key);
        for (int i = 0; i < len; i++) {
            key[i] = tolower(key[i]);
        }
        add_key(&db, key, value);
    }

    printf("Indexed keys:\n");
    print_keys(&db);

    return 0;
}