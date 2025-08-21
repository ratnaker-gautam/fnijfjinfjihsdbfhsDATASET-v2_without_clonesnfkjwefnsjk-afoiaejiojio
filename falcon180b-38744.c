//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

typedef struct {
    char *word;
    int count;
    struct node *next;
} node;

node *head = NULL;

void add_word(char *word) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = head;
    head = new_node;
}

void print_words() {
    node *curr_node = head;
    while (curr_node!= NULL) {
        printf("%s: %d\n", curr_node->word, curr_node->count);
        curr_node = curr_node->next;
    }
}

int main() {
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    FILE *fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *p = strtok(line, ",.!?;:");
        while (p!= NULL) {
            strcpy(word, p);
            add_word(word);
            p = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);
    print_words();

    return 0;
}