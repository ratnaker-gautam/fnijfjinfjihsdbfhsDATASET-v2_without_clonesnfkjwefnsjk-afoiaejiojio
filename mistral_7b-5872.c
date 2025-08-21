//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TABLE_SIZE 10000
#define KEY_LENGTH 50

typedef struct HashNode {
    char key[KEY_LENGTH];
    int value;
    struct HashNode *next;
} HashNode;

unsigned int hash(char *str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

HashNode *create_node(char *key, int value) {
    HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));

    strcpy(new_node->key, key);
    new_node->value = value;
    new_node->next = NULL;

    return new_node;
}

HashNode *search(HashNode **table, char *key) {
    unsigned int index = hash(key) % TABLE_SIZE;
    HashNode *current = table[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0)
            return current;
        current = current->next;
    }

    return NULL;
}

void insert(HashNode **table, char *key, int value) {
    HashNode *new_node = create_node(key, value);
    unsigned int index = hash(key) % TABLE_SIZE;

    if (table[index] == NULL) {
        table[index] = new_node;
    } else {
        HashNode *current = table[index];

        while (current->next != NULL)
            current = current->next;

        current->next = new_node;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <file> <search_pattern>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    char buffer[1024];
    HashNode *hash_table[TABLE_SIZE] = {0};

    while (read(fd, buffer, sizeof(buffer)) > 0) {
        char *token = strtok(buffer, " ");
        if (token == NULL)
            continue;

        int len = strlen(token);
        if (len < 5)
            continue;

        char key[len + 1];
        strcpy(key, token);
        for (int i = 0; i < len; i++) {
            key[i] = tolower(key[i]);
        }

        int value = ftell(fd) - (sizeof(buffer) - (strlen(buffer) % sizeof(buffer)));
        insert(hash_table, key, value);
    }

    close(fd);

    if (argc < 4) {
        printf("Searching for all patterns in the file:\n");
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode *current = hash_table[i];
            if (current != NULL) {
                printf("Key: %s, Value: %d\n", current->key, current->value);
            }
        }
    } else {
        char *search_pattern = argv[3];
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode *current = hash_table[i];
            if (current != NULL) {
                if (strstr(current->key, search_pattern) != NULL) {
                    lseek(fd, current->value, SEEK_SET);
                    char buffer[1024];
                    read(fd, buffer, sizeof(buffer));
                    printf("Match found at: %s\n", buffer);
                }
            }
        }
    }

    return 0;
}