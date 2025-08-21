//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Node structure for linked list
struct Node {
    char word[MAX_WORD_LENGTH];
    int count;
    struct Node* next;
};

// Function prototypes
struct Node* insertOrUpdate(struct Node* head, char* word);
void printWordCounts(struct Node* head);
void freeList(struct Node* head);
int isAlphaNumeric(char c);
void toLowerCase(char* str);

int main(int argc, char* argv[]) {
    FILE* file;
    char buffer[1024];
    struct Node* head = NULL;

    // Check for proper usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open file
    file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read words from the file
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char* token = strtok(buffer, " \n");
        while (token != NULL) {
            if (isAlphaNumeric(token[0])) { // Ignore invalid starting characters
                toLowerCase(token);
                head = insertOrUpdate(head, token);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    
    // Print word counts
    printWordCounts(head);
    
    // Free the linked list
    freeList(head);

    return EXIT_SUCCESS;
}

struct Node* insertOrUpdate(struct Node* head, char* word) {
    struct Node* current = head;
    struct Node* prev = NULL;

    // Find the word in the list
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++; // Increment count if word exists
            return head;
        }
        prev = current;
        current = current->next;
    }

    // If word not found, create a new node
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    strcpy(newNode->word, word);
    newNode->count = 1;
    newNode->next = NULL;

    // Insert new node into the list
    if (prev == NULL) {
        return newNode; // New head of the list
    } else {
        prev->next = newNode;
    }

    return head;
}

void printWordCounts(struct Node* head) {
    struct Node* current = head;
    printf("Word Counts:\n");
    
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void freeList(struct Node* head) {
    struct Node* current = head;
    struct Node* temp;

    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}

int isAlphaNumeric(char c) {
    return (isalpha(c) || isdigit(c));
}

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}