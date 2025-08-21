//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TABLE_SIZE 11

typedef struct {
    char name[32];
    int votes;
} Candidate;

typedef struct HashNode {
    Candidate data;
    struct HashNode *next;
} HashNode;

unsigned long hash(const char *str, int tableSize) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % tableSize;
}

HashNode* create_node(const char *name) {
    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));

    strcpy(newNode->data.name, name);
    newNode->data.votes = 0;
    newNode->next = NULL;

    return newNode;
}

void add_candidate(HashNode **table, const char *name) {
    unsigned long index = hash(name, TABLE_SIZE);

    if (!table[index])
        table[index] = create_node(name);
}

void add_vote(HashNode **table, const char *name) {
    unsigned long index = hash(name, TABLE_SIZE);
    HashNode *node = table[index];

    if (node) {
        node->data.votes++;
    }
}

void print_results(HashNode **table) {
    int i;

    printf("\n----------------------------------\n");
    printf("| Candidate Name          | Votes |\n");
    printf("----------------------------------\n");

    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("| %-20s       | %-5d |\n", table[i]->data.name, table[i]->data.votes);
        }
    }
}

int main() {
    HashNode *candidates[TABLE_SIZE];
    char names[10][32] = {"John Doe", "Jane Smith", "Mike Johnson", "Sarah Lee", "David Brown", "Emma Watson", "Tom Clark", "Lucy Davis", "Mark Taylor", "Olivia Carter"};

    int i, votes;

    for (i = 0; i < TABLE_SIZE; i++)
        candidates[i] = NULL;

    for (i = 0; i < 10; i++) {
        add_candidate(candidates, names[i]);
        printf("Voting for %s...\n", names[i]);
        add_vote(candidates, names[i]);
    }

    printf("\nTotal votes casted: %d\n", 10);
    print_results(candidates);

    for (i = 0; i < TABLE_SIZE; i++) {
        if (candidates[i]) {
            free(candidates[i]);
        }
    }

    return 0;
}