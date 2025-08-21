//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_TEXT_LEN 1000
#define MAX_SUMMARY_WORDS 10

typedef struct WordCount {
    char word[MAX_WORD_LEN];
    int count;
    struct WordCount *next;
} WordCount;

WordCount *head = NULL;

// Function to create a new word count node
WordCount *create_node(const char *word) {
    WordCount *new_node = (WordCount *)malloc(sizeof(WordCount));
    if (new_node) {
        strncpy(new_node->word, word, MAX_WORD_LEN);
        new_node->word[MAX_WORD_LEN - 1] = '\0'; // Ensure null-termination
        new_node->count = 1;
        new_node->next = NULL;
    }
    return new_node;
}

// Function to convert a string to lower case
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to add or update a word count in the linked list
void add_word(const char *word) {
    if (!head) {
        head = create_node(word);
        return;
    }

    WordCount *current = head;
    WordCount *previous = NULL;

    while (current) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        previous = current;
        current = current->next;
    }

    // If the word was not found, add it at the end of the list
    if (previous) {
        previous->next = create_node(word);
    }
}

// Function to read text input from the user
void read_text(char *text, size_t size) {
    printf("Enter the text (end with a blank line):\n");
    size_t length = 0;
    while (1) {
        char buffer[MAX_TEXT_LEN];
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            break;
        }
        
        if (strcmp(buffer, "\n") == 0) {
            break; // End input on blank line
        }
        
        length += strlen(buffer);
        if (length >= size) {
            printf("Text input exceeds maximum length. Truncating...\n");
            break;
        }

        strcat(text, buffer);
    }
}

// Function to summarize the word counts
void summarize() {
    WordCount *current = head;
    WordCount *word_array[MAX_SUMMARY_WORDS];
    int count = 0;

    // Store words in an array
    while (current && count < MAX_SUMMARY_WORDS) {
        word_array[count] = current;
        count++;
        current = current->next;
    }

    // Simple selection sort by count to find the most frequent words
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (word_array[i]->count < word_array[j]->count) {
                WordCount *temp = word_array[i];
                word_array[i] = word_array[j];
                word_array[j] = temp;
            }
        }
    }

    // Print summary
    printf("\nSummary of most frequent words:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_array[i]->word, word_array[i]->count);
    }
}

// Function to free memory
void free_memory() {
    WordCount *current = head;
    while (current) {
        WordCount *temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    char text[MAX_TEXT_LEN] = "";

    read_text(text, sizeof(text));

    char *token = strtok(text, " \n\t\r.,!?;:-");
    while (token) {
        to_lower(token);
        add_word(token);
        token = strtok(NULL, " \n\t\r.,!?;:-");
    }

    summarize();
    free_memory();

    return 0;
}