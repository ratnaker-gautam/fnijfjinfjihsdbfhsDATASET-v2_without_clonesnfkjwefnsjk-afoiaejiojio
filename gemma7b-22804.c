//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 512

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* createNode(char data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtTail(Node* head, char data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
    head = newNode;
}

void summarizeText(char* text) {
    int textLength = strlen(text);
    Node* head = NULL;
    for (int i = 0; i < textLength; i++) {
        insertAtTail(head, text[i]);
    }

    int summaryLength = textLength / 3;
    char* summary = (char*)malloc(summaryLength);
    summary[0] = '\0';

    Node* current = head;
    for (int i = 0; i < summaryLength && current; i++) {
        summary[i] = current->data;
        current = current->next;
    }

    printf("%s", summary);
}

int main() {
    char* text = "This text is too long. It needs to be summarized. I am a text summarizer. I can help you summarize text. I am a very powerful text summarizer.";
    summarizeText(text);

    return 0;
}