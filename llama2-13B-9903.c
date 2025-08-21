//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024
#define HASH_TABLE_SIZE 1009

typedef struct {
    char *name;
    int age;
} user_t;

typedef struct {
    user_t users[HASH_TABLE_SIZE];
} hash_table_t;

hash_table_t *create_hash_table(void) {
    hash_table_t *table = (hash_table_t *)calloc(1, sizeof(hash_table_t));
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        table->users[i].name = (char *)calloc(1, BUFFER_SIZE);
        table->users[i].age = -1;
    }
    return table;
}

void insert_user(hash_table_t *table, char *name, int age) {
    int hash_value = hash(name, strlen(name));
    table->users[hash_value].name = name;
    table->users[hash_value].age = age;
}

int find_user(hash_table_t *table, char *name) {
    int hash_value = hash(name, strlen(name));
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (strcmp(table->users[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    hash_table_t *table = create_hash_table();

    // Insert some users
    insert_user(table, "Alice", 25);
    insert_user(table, "Bob", 30);
    insert_user(table, "Charlie", 20);

    // Find a user by name
    int index = find_user(table, "Alice");
    if (index != -1) {
        printf("Found Alice at index %d\n", index);
    } else {
        printf("Alice not found\n");
    }

    // Remove a user
    remove_user(table, "Bob");

    // Find the user again
    index = find_user(table, "Bob");
    if (index != -1) {
        printf("Found Bob at index %d\n", index);
    } else {
        printf("Bob not found\n");
    }

    return 0;
}

void remove_user(hash_table_t *table, char *name) {
    int hash_value = hash(name, strlen(name));
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (strcmp(table->users[i].name, name) == 0) {
            memset(table->users[i].name, 0, BUFFER_SIZE);
            table->users[i].age = -1;
            break;
        }
    }
}

int hash(char *str, int len) {
    int hash_value = 0;
    for (int i = 0; i < len; i++) {
        hash_value = (hash_value << 1) + (str[i] << 1);
    }
    return hash_value;
}