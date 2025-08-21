//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data[MAX_BUFFER_SIZE];
    struct Node* next;
} Node;

void parseXML(char* xmlData) {
    Node* head = NULL;
    Node* tail = NULL;

    // Allocate memory for the first node
    head = (Node*)malloc(sizeof(Node));
    tail = head;

    // Parse the XML data, line by line
    char* line = strtok(xmlData, "\n");
    while (line) {
        // Extract the tag and data from the line
        char* tag = strstr(line, "<");
        char* data = strstr(line, ">");
        char* closingTag = strstr(line, "</");

        // Allocate memory for the node
        Node* newNode = (Node*)malloc(sizeof(Node));

        // Copy the tag and data into the node
        strcpy(newNode->data, tag);
        strcpy(newNode->data + strlen(tag) + 1, data);

        // Add the node to the tail
        if (tail) {
            tail->next = newNode;
            tail = newNode;
        } else {
            head = newNode;
            tail = newNode;
        }
        line = strtok(NULL, "\n");
    }

    // Print the nodes
    Node* current = head;
    while (current) {
        printf("Tag: %s, Data: %s\n", current->data, current->data + strlen(current->data) + 1);
        current = current->next;
    }
}

int main() {
    char xmlData[] = "<root><person><name>John Doe</name><age>30</age></person></root>";
    parseXML(xmlData);

    return 0;
}