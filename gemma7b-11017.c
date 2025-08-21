//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data[MAX_BUFFER_SIZE];
    struct Node* next;
} Node;

void parseJson(char* jsonStr)
{
    Node* head = NULL;
    Node* tail = NULL;
    char* currentKey = NULL;
    char* currentValue = NULL;

    // Allocate memory for the first node
    head = malloc(sizeof(Node));
    tail = head;

    // Iterate over the JSON string
    for (int i = 0; jsonStr[i] != '\0'; i++)
    {
        // Check if the current character is a key-value pair delimiter
        if (jsonStr[i] == ':')
        {
            // Allocate memory for the key and value nodes
            currentKey = malloc(MAX_BUFFER_SIZE);
            currentValue = malloc(MAX_BUFFER_SIZE);

            // Copy the key and value from the JSON string
            memcpy(currentKey, jsonStr + i + 1, strlen(jsonStr + i + 1));
            memcpy(currentValue, jsonStr + i + 2 + strlen(currentKey) + 1, strlen(jsonStr + i + 2 + strlen(currentKey) + 1));

            // Add the key-value pair to the linked list
            tail->next = malloc(sizeof(Node));
            tail = tail->next;
            tail->data[0] = '\0';
            sprintf(tail->data, "%s: %s", currentKey, currentValue);
        }
    }

    // Free the memory allocated for the nodes
    free(head);
}

int main()
{
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";

    parseJson(jsonStr);

    return 0;
}