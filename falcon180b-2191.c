//Falcon-180B DATASET v1.0 Category: File handling ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000

struct node {
    char *word;
    int count;
    struct node *next;
};

struct node *create_node(char *word) {
    struct node *new_node = (struct node *) malloc(sizeof(struct node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void add_word_count(struct node *head, char *word) {
    struct node *curr_node = head;
    while (curr_node!= NULL) {
        if (strcmp(curr_node->word, word) == 0) {
            curr_node->count++;
            return;
        }
        curr_node = curr_node->next;
    }
    curr_node = create_node(word);
    curr_node->next = head;
    head = curr_node;
}

void print_word_counts(struct node *head) {
    struct node *curr_node = head;
    while (curr_node!= NULL) {
        printf("%s: %d\n", curr_node->word, curr_node->count);
        curr_node = curr_node->next;
    }
}

void free_word_counts(struct node *head) {
    struct node *curr_node = head;
    while (curr_node!= NULL) {
        free(curr_node->word);
        free(curr_node);
        curr_node = curr_node->next;
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char word[MAX_LINE_SIZE];
    struct node *head = NULL;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            add_word_count(head, word);
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    print_word_counts(head);

    free_word_counts(head);

    return 0;
}