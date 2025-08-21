//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} KeyValue;

int num_keys = 0;
KeyValue keys[MAX_NUM_KEYS];

void add_key(char* key, char* val) {
    if (num_keys >= MAX_NUM_KEYS) {
        printf("Error: Too many keys\n");
        exit(1);
    }
    strcpy(keys[num_keys].key, key);
    strcpy(keys[num_keys].val, val);
    num_keys++;
}

void print_keys() {
    for (int i = 0; i < num_keys; i++) {
        printf("%s -> %s\n", keys[i].key, keys[i].val);
    }
}

int main() {
    add_key("apple", "red");
    add_key("banana", "yellow");
    add_key("cherry", "red");
    add_key("date", "brown");
    add_key("elderberry", "purple");
    add_key("fig", "purple");
    add_key("grape", "green");
    add_key("honeydew", "green");
    add_key("kiwi", "brown");
    add_key("lemon", "yellow");
    add_key("mango", "orange");
    add_key("nectarine", "red");
    add_key("orange", "orange");
    add_key("peach", "red");
    add_key("plum", "purple");
    add_key("quince", "yellow");
    add_key("raspberry", "red");
    add_key("strawberry", "red");
    add_key("tangerine", "orange");
    add_key("watermelon", "green");

    print_keys();

    return 0;
}