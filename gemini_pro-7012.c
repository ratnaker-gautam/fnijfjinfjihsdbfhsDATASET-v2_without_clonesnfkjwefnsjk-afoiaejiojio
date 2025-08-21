//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structure to store the word count
typedef struct word_count {
    char *word;
    int count;
    struct word_count *next;
} word_count_t;

// Function to create a new word count node
word_count_t *new_word_count(const char *word) {
    word_count_t *node = malloc(sizeof(word_count_t));
    if (node == NULL) {
        perror("malloc");
        exit(1);
    }
    node->word = strdup(word);
    node->count = 1;
    node->next = NULL;
    return node;
}

// Function to insert a word into the word count list
void insert_word(word_count_t **head, const char *word) {
    word_count_t *new_node = new_word_count(word);
    if (*head == NULL) {
        *head = new_node;
    } else {
        word_count_t *curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = new_node;
    }
}

// Function to count the words in a file
int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }
    int word_count = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " \n\t");
        while (word != NULL) {
            word_count++;
            word = strtok(NULL, " \n\t");
        }
    }
    fclose(file);
    return word_count;
}

// Function to print the word count list
void print_word_count(word_count_t *head) {
    word_count_t *curr = head;
    while (curr != NULL) {
        printf("%s: %d\n", curr->word, curr->count);
        curr = curr->next;
    }
}

// Function to free the word count list
void free_word_count(word_count_t *head) {
    word_count_t *curr = head;
    while (curr != NULL) {
        word_count_t *next = curr->next;
        free(curr->word);
        free(curr);
        curr = next;
    }
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    int word_count = count_words(argv[1]);
    printf("Total word count: %d\n", word_count);

    word_count_t *head = NULL;
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " \n\t");
        while (word != NULL) {
            insert_word(&head, word);
            word = strtok(NULL, " \n\t");
        }
    }
    fclose(file);

    print_word_count(head);
    free_word_count(head);

    return 0;
}