//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

int num_records = 0;
Record records[MAX_NUM_KEYS];

void initialize() {
    num_records = 0;
}

int hash_key(char* key) {
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % MAX_NUM_KEYS;
}

void insert_record(char* key, char* value) {
    int index = hash_key(key);
    while (records[index].key[0]!= '\0' && strcmp(records[index].key, key)!= 0) {
        index = (index + 1) % MAX_NUM_KEYS;
    }
    strcpy(records[index].key, key);
    strcpy(records[index].value, value);
    num_records++;
}

void search_record(char* key) {
    int index = hash_key(key);
    while (records[index].key[0]!= '\0' && strcmp(records[index].key, key)!= 0) {
        index = (index + 1) % MAX_NUM_KEYS;
    }
    if (records[index].key[0] == '\0') {
        printf("Record not found.\n");
    } else {
        printf("Value: %s\n", records[index].value);
    }
}

void delete_record(char* key) {
    int index = hash_key(key);
    while (records[index].key[0]!= '\0' && strcmp(records[index].key, key)!= 0) {
        index = (index + 1) % MAX_NUM_KEYS;
    }
    if (records[index].key[0] == '\0') {
        printf("Record not found.\n");
    } else {
        records[index].key[0] = '\0';
        records[index].value[0] = '\0';
        num_records--;
    }
}

int main() {
    initialize();
    insert_record("apple", "red");
    insert_record("banana", "yellow");
    insert_record("cherry", "red");
    search_record("apple");
    delete_record("banana");
    search_record("banana");
    return 0;
}