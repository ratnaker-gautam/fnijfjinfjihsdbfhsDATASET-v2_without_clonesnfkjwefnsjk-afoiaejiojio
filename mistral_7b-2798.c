//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 11

typedef struct HashNode {
    char name[32];
    int votes;
} HashNode;

unsigned int hash(char *str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

void init_table(HashNode table[TABLE_SIZE]) {
    int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].votes = 0;
        strcpy(table[i].name, "");
    }
}

HashNode *find_candidate(HashNode table[TABLE_SIZE], char *name) {
    unsigned int index = hash(name) % TABLE_SIZE;

    while (strcmp(table[index].name, "") && strcmp(table[index].name, name)) {
        index = (index + 1) % TABLE_SIZE;

        if (index == hash(name) % TABLE_SIZE) {
            fprintf(stderr, "Could not find candidate %s.\n", name);
            return NULL;
        }
    }

    return &table[index];
}

void vote(HashNode table[TABLE_SIZE], char *name) {
    HashNode *candidate = find_candidate(table, name);

    if (candidate != NULL)
        candidate->votes++;
}

void print_results(HashNode table[TABLE_SIZE]) {
    int i;

    printf("\nResults:\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i].votes > 0)
            printf("%s: %d votes\n", table[i].name, table[i].votes);
    }
}

int main() {
    FILE *file;
    HashNode table[TABLE_SIZE];
    char line[128], name[32];
    int num_voters;

    file = fopen("voters.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file voters.txt.\n");
        return 1;
    }

    init_table(table);

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%s", name);
        name[strcspn(name, "\n")] = '\0';
        vote(table, name);
    }

    fclose(file);

    print_results(table);

    return 0;
}