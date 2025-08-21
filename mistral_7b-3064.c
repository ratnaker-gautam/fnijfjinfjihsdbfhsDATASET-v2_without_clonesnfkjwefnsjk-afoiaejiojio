//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Word {
    char* data;
    struct Word* next;
} Word;

void reverseWords(Word** head) {
    Word* current = *head;
    Word* previous = NULL;

    while (current != NULL) {
        Word* next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }

    *head = previous;
}

void addWord(Word** head, char* word) {
    Word* newWord = (Word*)malloc(sizeof(Word));

    if (newWord == NULL) {
        printf("Memory error\n");
        return;
    }

    newWord->data = strdup(word);
    newWord->next = *head;
    *head = newWord;
}

int main() {
    char sentence[100];
    char token[20];
    char* tokenizer = " ";
    Word* head = NULL;

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Tokenize the sentence
    char* word = strtok(sentence, tokenizer);

    while (word != NULL) {
        addWord(&head, word);
        word = strtok(NULL, tokenizer);
    }

    // Reverse the order of words
    reverseWords(&head);

    // Print the reversed sentence
    Word* current = head;

    while (current != NULL) {
        printf("%s ", current->data);
        current = current->next;
    }

    printf("\n");

    // Free memory
    while (head != NULL) {
        Word* temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }

    return 0;
}