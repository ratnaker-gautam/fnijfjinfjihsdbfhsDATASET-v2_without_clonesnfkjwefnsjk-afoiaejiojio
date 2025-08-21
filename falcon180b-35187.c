//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000

struct node {
    char *word;
    int count;
    struct node *next;
};

struct node *hash[26];

void init() {
    int i;
    for (i = 0; i < 26; i++) {
        hash[i] = NULL;
    }
}

int hash_func(char *word) {
    int sum = 0;
    int i = 0;
    while (word[i]) {
        if (isalpha(word[i])) {
            sum += tolower(word[i]) - 'a';
        }
        i++;
    }
    return sum % 26;
}

void insert(char *word) {
    int index = hash_func(word);
    struct node *new_node = (struct node*) malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = hash[index];
    hash[index] = new_node;
}

void print_hash() {
    int i;
    for (i = 0; i < 26; i++) {
        struct node *temp = hash[i];
        while (temp) {
            printf("%s %d\n", temp->word, temp->count);
            temp = temp->next;
        }
    }
}

int main() {
    init();
    char line[MAX_SIZE];
    while (fgets(line, MAX_SIZE, stdin)) {
        char *word = strtok(line, ",.?!;:");
        while (word) {
            insert(word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    print_hash();
    return 0;
}