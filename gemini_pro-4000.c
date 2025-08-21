//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Create a node for the linked list
struct node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct node *next;
};

// Create a new node
struct node *create_node(char *word) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        perror("Error allocating memory for new node");
        exit(EXIT_FAILURE);
    }
    strcpy(new_node->word, word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

// Insert a node into the linked list
void insert_node(struct node **head, struct node *new_node) {
    if (*head == NULL) {
        *head = new_node;
    } else {
        struct node *current_node = *head;
        while (current_node->next != NULL) {
            current_node = current_node->next;
        }
        current_node->next = new_node;
    }
}

// Find a node in the linked list
struct node *find_node(struct node *head, char *word) {
    struct node *current_node = head;
    while (current_node != NULL) {
        if (strcmp(current_node->word, word) == 0) {
            return current_node;
        }
        current_node = current_node->next;
    }
    return NULL;
}

// Count the number of words in a string
int count_words(char *string) {
    int count = 0;
    int i = 0;
    int in_word = 0;
    while (string[i] != '\0') {
        if (isalnum(string[i])) {
            if (!in_word) {
                count++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
        i++;
    }
    return count;
}

// Print the linked list
void print_list(struct node *head) {
    struct node *current_node = head;
    while (current_node != NULL) {
        printf("%s: %d\n", current_node->word, current_node->count);
        current_node = current_node->next;
    }
}

// Free the linked list
void free_list(struct node *head) {
    struct node *current_node = head;
    while (current_node != NULL) {
        struct node *next_node = current_node->next;
        free(current_node);
        current_node = next_node;
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Create a linked list to store the words
    struct node *head = NULL;

    // Read the file line by line
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&line, &len, file)) != -1) {
        // Tokenize the line
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            // Convert the token to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Find the node for the token
            struct node *node = find_node(head, token);
            if (node == NULL) {
                // Create a new node for the token
                node = create_node(token);
                insert_node(&head, node);
            } else {
                // Increment the count for the token
                node->count++;
            }

            // Get the next token
            token = strtok(NULL, " \t\n");
        }
    }

    // Free the line buffer
    free(line);

    // Close the file
    fclose(file);

    // Print the linked list
    print_list(head);

    // Free the linked list
    free_list(head);

    return EXIT_SUCCESS;
}