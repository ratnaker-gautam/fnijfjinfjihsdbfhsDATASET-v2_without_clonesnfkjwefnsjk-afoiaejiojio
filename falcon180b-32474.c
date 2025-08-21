//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

int num_keys = 0;
KeyValue keys[MAX_NUM_KEYS];
int num_values = 0;
char values[MAX_NUM_VALUES][MAX_VALUE_LENGTH];

void add_key(char *key) {
    if (num_keys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of keys reached.\n");
        exit(1);
    }
    strcpy(keys[num_keys].key, key);
    num_keys++;
}

void add_value(char *value) {
    if (num_values >= MAX_NUM_VALUES) {
        printf("Error: Maximum number of values reached.\n");
        exit(1);
    }
    strcpy(values[num_values], value);
    num_values++;
}

void build_index() {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int i = 0;
    while (fgets(key, MAX_KEY_LENGTH, stdin)!= NULL) {
        if (i >= MAX_NUM_KEYS) {
            printf("Error: Maximum number of keys reached.\n");
            exit(1);
        }
        strcpy(keys[i].key, key);
        add_value(fgets(value, MAX_VALUE_LENGTH, stdin));
        i++;
    }
}

void search_index(char *query) {
    int i = 0;
    while (i < num_keys) {
        if (strstr(keys[i].key, query)!= NULL) {
            printf("%s\n", keys[i].value);
        }
        i++;
    }
}

int main() {
    printf("Enter keys and values, one per line.\n");
    printf("Press enter twice to finish.\n");
    build_index();
    printf("Index built.\n");
    char query[MAX_KEY_LENGTH];
    while (fgets(query, MAX_KEY_LENGTH, stdin)!= NULL) {
        search_index(query);
    }
    return 0;
}