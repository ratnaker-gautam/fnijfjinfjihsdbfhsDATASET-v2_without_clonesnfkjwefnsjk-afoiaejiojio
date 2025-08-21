//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define INITIAL_LIST_SIZE 10

typedef struct WordFrequency {
    char* word;
    int count;
    struct WordFrequency* next;
} WordFrequency;

WordFrequency* createWordNode(const char* word) {
    WordFrequency* newNode = (WordFrequency*)malloc(sizeof(WordFrequency));
    newNode->word = (char*)malloc(strlen(word) + 1);
    strcpy(newNode->word, word);
    newNode->count = 1;
    newNode->next = NULL;
    return newNode;
}

void insertOrUpdateWord(WordFrequency** head, const char* word) {
    WordFrequency* current = *head;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        current = current->next;
    }
    
    WordFrequency* newNode = createWordNode(word);
    newNode->next = *head;
    *head = newNode;
}

void printWordFrequencies(WordFrequency* head) {
    WordFrequency* current = head;
    printf("Word Frequencies:\n");
    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void freeMemory(WordFrequency* head) {
    WordFrequency* current = head;
    while (current != NULL) {
        WordFrequency* temp = current;
        current = current->next;
        free(temp->word);
        free(temp);
    }
}

void countWordFrequencies() {
    WordFrequency* head = NULL;
    char inputBuffer[1024];
    
    printf("Enter text (type 'END' on a new line to finish):\n");

    while (1) {
        fgets(inputBuffer, sizeof(inputBuffer), stdin);
        if (strncmp(inputBuffer, "END", 3) == 0) {
            break;
        }
        
        char* token = strtok(inputBuffer, " \n");
        while (token != NULL) {
            insertOrUpdateWord(&head, token);
            token = strtok(NULL, " \n");
        }
    }
    
    printWordFrequencies(head);
    freeMemory(head);
}

int main() {
    countWordFrequencies();
    return 0;
}