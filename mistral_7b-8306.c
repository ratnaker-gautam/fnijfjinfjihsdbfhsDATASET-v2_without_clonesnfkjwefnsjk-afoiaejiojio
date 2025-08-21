//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TABLE_SIZE 101

typedef struct {
    char name[50];
    char value[100];
} ResumeItem;

typedef struct HashNode {
    ResumeItem item;
    struct HashNode *next;
} HashNode;

unsigned int hash(const char *str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

void parse_line(char *line, HashNode **hash_table) {
    char *token = strtok(line, ":");
    char key[50];
    char value[100];
    int index;

    strcpy(key, token);
    token = strtok(NULL, ":");
    strcpy(value, token);

    index = hash(key);

    HashNode *new_node = (HashNode *)malloc(sizeof(HashNode));
    new_node->item.name[strnlen(key, sizeof(new_node->item.name) - 1)] = '\0';
    strcpy(new_node->item.value, value);

    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

int main(int argc, char **argv) {
    FILE *file;
    char line[1024];
    HashNode *hash_table[TABLE_SIZE];

    for (int i = 0; i < TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }

    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        parse_line(line, hash_table);
    }

    fclose(file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i] != NULL) {
            printf("Key: %s\n", hash_table[i]->item.name);
            printf("Value: %s\n", hash_table[i]->item.value);
            HashNode *temp = hash_table[i];
            hash_table[i] = hash_table[i]->next;
            free(temp);
        }
    }

    return 0;
}