//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

struct node {
    char *word;
    int frequency;
    struct node *next;
};

struct node *create_node(char *word) {
    struct node *new_node = (struct node *) malloc(sizeof(struct node));
    new_node->word = word;
    new_node->frequency = 1;
    new_node->next = NULL;
    return new_node;
}

struct node *add_word(struct node *head, char *word) {
    struct node *current = head;
    while (current!= NULL) {
        if (strcmp(current->word, word) == 0) {
            current->frequency++;
            return head;
        }
        current = current->next;
    }
    struct node *new_node = create_node(word);
    new_node->next = head;
    head = new_node;
    return head;
}

void print_word_cloud(struct node *head) {
    int max_frequency = 1;
    struct node *current = head;
    while (current!= NULL) {
        if (current->frequency > max_frequency) {
            max_frequency = current->frequency;
        }
        current = current->next;
    }
    current = head;
    while (current!= NULL) {
        int bar_length = (int) ((float) current->frequency / max_frequency * 50.0);
        printf("%s ", current->word);
        for (int i = 0; i < bar_length; i++) {
            printf("#");
        }
        printf("\n");
        current = current->next;
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a text:\n");
    fgets(input, MAX_LENGTH, stdin);
    char *word = strtok(input, ",.?!;:\"'");
    struct node *head = NULL;
    while (word!= NULL) {
        head = add_word(head, word);
        word = strtok(NULL, ",.?!;:\"'");
    }
    printf("Word Cloud:\n");
    print_word_cloud(head);
    return 0;
}