//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TABLE_SIZE 10000
#define DATA_SIZE 128
#define HASH_FUNCTION(key, i) ((key % TABLE_SIZE) + i)

typedef struct {
    int key;
    char data[DATA_SIZE];
    struct node *next;
} Node;

typedef struct {
    int table[TABLE_SIZE];
    pthread_mutex_t mutex;
} HashTable;

void create_hash_table(HashTable *hash_table) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        hash_table->table[i] = -1;
    }
    pthread_mutex_init(&hash_table->mutex, NULL);
}

int get_hash_index(HashTable *hash_table, int key) {
    int i = 0;
    return HASH_FUNCTION(key, i);
}

Node *create_new_node(int key, char *data) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    new_node->key = key;
    strcpy(new_node->data, data);
    new_node->next = NULL;
    return new_node;
}

int insert_node(HashTable *hash_table, int key, char *data) {
    int index = get_hash_index(hash_table, key);
    Node *current_node = hash_table->table[index];

    pthread_mutex_lock(&hash_table->mutex);

    while (current_node != NULL && current_node->key != key) {
        current_node = current_node->next;
    }

    if (current_node == NULL) {
        hash_table->table[index] = create_new_node(key, data);
    } else {
        strcpy(current_node->data, data);
    }

    pthread_mutex_unlock(&hash_table->mutex);

    return 0;
}

int retrieve_node(HashTable *hash_table, int key, char *buffer) {
    int index = get_hash_index(hash_table, key);
    Node *current_node = hash_table->table[index];

    pthread_mutex_lock(&hash_table->mutex);

    while (current_node != NULL && current_node->key != key) {
        current_node = current_node->next;
    }

    if (current_node == NULL) {
        pthread_mutex_unlock(&hash_table->mutex);
        return -1;
    }

    strcpy(buffer, current_node->data);
    pthread_mutex_unlock(&hash_table->mutex);

    return 0;
}

int main() {
    HashTable hash_table;
    create_hash_table(&hash_table);

    // Sample usage
    int i;
    for (i = 0; i < 10000; i++) {
        char data[DATA_SIZE];
        snprintf(data, DATA_SIZE, "Data %d", i);
        insert_node(&hash_table, i, data);
    }

    for (i = 0; i < 1000; i++) {
        int key;
        char buffer[DATA_SIZE];
        scanf("%d", &key);
        retrieve_node(&hash_table, key, buffer);
        printf("Retrieved: %s\n", buffer);
    }

    return 0;
}