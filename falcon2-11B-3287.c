//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 10000

typedef struct {
    char word[100];
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
} linked_list;

void read_file(char *filename, char *buffer) {
    // Read the entire file into the buffer
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    fread(buffer, 1, MAX_BUFFER_SIZE, file);
    fclose(file);
}

void free_buffer(char *buffer) {
    free(buffer);
}

void count_words(char *buffer, linked_list *word_list) {
    char *word = strtok(buffer, " \n\t");
    while (word!= NULL) {
        node *new_node = (node *)malloc(sizeof(node));
        strcpy(new_node->word, word);
        new_node->next = NULL;
        if (word_list->head == NULL) {
            word_list->head = word_list->tail = new_node;
        } else {
            word_list->tail->next = new_node;
            word_list->tail = new_node;
        }
        word = strtok(NULL, " \n\t");
    }
}

void sort_words(linked_list *word_list) {
    node *current = word_list->head;
    node *prev = NULL;
    while (current!= NULL) {
        node *next = current->next;
        while (next!= NULL) {
            if (strcmp(current->word, next->word) > 0) {
                node *temp = current;
                current = next;
                next = temp->next;
                free(temp);
            } else {
                break;
            }
        }
        prev = current;
        current = next;
    }
    word_list->head = prev;
}

void print_sorted_words(linked_list *word_list) {
    node *current = word_list->head;
    while (current!= NULL) {
        printf("%s\n", current->word);
        current = current->next;
    }
}

void reverse_list(linked_list *word_list) {
    node *current = word_list->head;
    node *prev = NULL;
    while (current!= NULL) {
        node *next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    word_list->head = prev;
}

void print_reversed_words(linked_list *word_list) {
    node *current = word_list->head;
    while (current!= NULL) {
        printf("%s\n", current->word);
        current = current->next;
    }
}

void write_sorted_words(char *filename, linked_list *word_list) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    node *current = word_list->head;
    while (current!= NULL) {
        fprintf(file, "%s\n", current->word);
        current = current->next;
    }
    fclose(file);
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    linked_list word_list;
    word_list.head = NULL;
    word_list.tail = NULL;

    char *filename = "input.txt";
    read_file(filename, buffer);
    count_words(buffer, &word_list);
    sort_words(&word_list);
    print_sorted_words(&word_list);
    write_sorted_words(filename, &word_list);
    reverse_list(&word_list);
    print_reversed_words(&word_list);
    write_sorted_words(filename, &word_list);

    return 0;
}