//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define DICT_SIZE 10000
#define LINE_SIZE  BUFSIZ

// Node structure to represent each word in the linked list dictionary
typedef struct Node {
    char word[MAX_WORD_LEN];
    struct Node *next;
} Node;

// Function to create a new node
Node* createNode(const char *word) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode) {
        strncpy(newNode->word, word, MAX_WORD_LEN);
        newNode->word[MAX_WORD_LEN - 1] = '\0'; // Ensure null termination
        newNode->next = NULL;
    }
    return newNode;
}

// Function to insert a word into the linked list
void insertWord(Node **head, const char *word) {
    Node *newNode = createNode(word);
    if (newNode) {
        newNode->next = *head;
        *head = newNode;
    }
}

// Function to check if a word is in the dictionary
int checkWord(Node *head, const char *word) {
    Node *current = head;
    while (current != NULL) {
        if (strcasecmp(current->word, word) == 0) {
            return 1; // Word found
        }
        current = current->next;
    }
    return 0; // Word not found
}

// Function to load dictionary from a file
Node* loadDictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return NULL;
    }
    
    Node *head = NULL;
    char buffer[MAX_WORD_LEN];
    
    while (fgets(buffer, sizeof(buffer), file)) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        insertWord(&head, buffer);
    }
    
    fclose(file);
    return head;
}

// Function to free the linked list of words
void freeDictionary(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
}

// Function to check spelling in a text file against the dictionary
void checkSpellingInFile(Node *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open text file");
        return;
    }
    
    char line[LINE_SIZE];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            // Clean token by removing punctuation
            char cleanWord[MAX_WORD_LEN];
            int i = 0;
            for (int j = 0; token[j] != '\0'; j++) {
                if (isalpha(token[j]) || token[j] == '\'') {
                    cleanWord[i++] = tolower(token[j]);
                }
            }
            cleanWord[i] = '\0'; // Null terminate the cleaned word

            // Check spelling
            if (strlen(cleanWord) > 0 && !checkWord(dict, cleanWord)) {
                printf("Misspelled word: %s\n", token);
            }

            token = strtok(NULL, " \n");
        }
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load the dictionary into a linked list
    Node *dictionary = loadDictionary(argv[1]);
    if (!dictionary) {
        return EXIT_FAILURE;
    }

    // Check spelling in the provided text file
    checkSpellingInFile(dictionary, argv[2]);

    // Clean up the dictionary
    freeDictionary(dictionary);
    return EXIT_SUCCESS;
}