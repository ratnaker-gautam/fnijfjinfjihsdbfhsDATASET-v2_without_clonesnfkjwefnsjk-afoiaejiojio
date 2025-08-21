//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct node {
    char *word;
    int freq;
    struct node *next;
} Node;

Node *create_node(char *word, int freq) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    new_node->word = strdup(word);
    new_node->freq = freq;
    new_node->next = NULL;
    return new_node;
}

void insert_word(Node *head, char *word, int freq) {
    Node *new_node = create_node(word, freq);
    if (head == NULL) {
        head = new_node;
        return;
    }
    Node *temp = head;
    while (temp->next!= NULL && temp->next->freq > freq) {
        temp = temp->next;
    }
    new_node->next = temp->next;
    temp->next = new_node;
}

void print_words(Node *head) {
    while (head!= NULL) {
        printf("%s %d\n", head->word, head->freq);
        head = head->next;
    }
}

int main() {
    char line[1000];
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    Node *head = NULL;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            int freq = 0;
            Node *temp = head;
            while (temp!= NULL) {
                if (strcmp(temp->word, word) == 0) {
                    temp->freq++;
                    freq = temp->freq;
                    break;
                }
                temp = temp->next;
            }
            if (freq == 0) {
                insert_word(head, word, 1);
            }
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }
    fclose(fp);
    printf("Frequency of words:\n");
    print_words(head);
    return 0;
}