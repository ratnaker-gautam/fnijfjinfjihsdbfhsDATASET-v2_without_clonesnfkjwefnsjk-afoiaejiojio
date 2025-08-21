//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Some fancy macros to make the code a bit more readable.
#define CHECK_ALLOC(ptr) \
    if (!(ptr)) { \
        perror("Memory allocation failed"); \
        exit(EXIT_FAILURE); \
    }

#define FREE_AND_CHECK(ptr) \
    if (ptr) { \
        free(ptr); \
        ptr = NULL; \
    }

// Define a structure to represent a word.
typedef struct word {
    char *value;
    struct word *next;
} word_t;

// Define a function to create a new word.
word_t *create_word(const char *value) {
    word_t *new_word = (word_t *)malloc(sizeof(word_t));
    CHECK_ALLOC(new_word);

    new_word->value = (char *)malloc(strlen(value) + 1);
    CHECK_ALLOC(new_word->value);
    strcpy(new_word->value, value);

    new_word->next = NULL;

    return new_word;
}

// Define a function to add a word to a linked list of words.
void add_word(word_t **head, word_t *new_word) {
    if (!*head) {
        *head = new_word;
    } else {
        word_t *current = *head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_word;
    }
}

// Define a function to free a linked list of words.
void free_words(word_t *head) {
    while (head) {
        word_t *next = head->next;
        FREE_AND_CHECK(head->value);
        FREE_AND_CHECK(head);
        head = next;
    }
}

// Define the main function.
int main(int argc, char *argv[]) {
    // Check if the user provided enough arguments.
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the input file.
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // Create a linked list to store the words.
    word_t *head = NULL;

    // Read the file line by line.
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words.
        char *token = strtok(line, " ,.-!\n");
        while (token) {
            // Create a new word and add it to the linked list.
            word_t *new_word = create_word(token);
            add_word(&head, new_word);

            // Get the next token.
            token = strtok(NULL, " ,.-!\n");
        }
    }

    // Close the input file.
    fclose(file);

    // Count the number of words in the linked list.
    int word_count = 0;
    word_t *current = head;
    while (current) {
        word_count++;
        current = current->next;
    }

    // Print the word count.
    printf("Word count: %d\n", word_count);

    // Free the linked list of words.
    free_words(head);

    return EXIT_SUCCESS;
}