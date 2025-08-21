//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAG_LENGTH 256
#define MAX_CONTENT_LENGTH 1024

typedef struct Node {
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    struct Node* next;
} Node;

Node* createNode(const char* tag, const char* content) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->tag, tag, MAX_TAG_LENGTH);
    strncpy(newNode->content, content, MAX_CONTENT_LENGTH);
    newNode->next = NULL;
    return newNode;
}

void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void printList(Node* head) {
    while (head != NULL) {
        printf("Tag: %s, Content: %s\n", head->tag, head->content);
        head = head->next;
    }
}

int isWhitespace(char c) {
    return isspace(c);
}

void parseXML(const char* xml, Node** head) {
    const char* pos = xml;
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    while (*pos) {
        // Skip whitespace
        while (*pos && isWhitespace(*pos)) pos++;

        // Find the start of a tag
        if (*pos != '<') {
            fprintf(stderr, "Malformed XML: expected '<' but found '%c'\n", *pos);
            return;
        }
        pos++;

        // Extract the tag name
        char* tagStart = (char*)pos;
        while (*pos && *pos != '>') {
            if (isWhitespace(*pos)) break;  // End tag name at whitespace
            pos++;
        }
        strncpy(tag, tagStart, pos - tagStart);
        tag[pos - tagStart] = '\0'; // Null-terminate the tag

        // Skip the tag's closing bracket
        if (*pos == '>') pos++;
        else {
            fprintf(stderr, "Malformed XML: expected '>' but found '%c'\n", *pos);
            return;
        }

        // Extract the content until the closing tag
        char* contentStart = (char*)pos;
        while (*pos && *pos != '<') {
            pos++;
        }
        strncpy(content, contentStart, pos - contentStart);
        content[pos - contentStart] = '\0'; // Null-terminate the content

        // Check for closing tag
        if (*pos == '<') {
            pos++;
            if (*pos == '/') {
                pos++; // Skip '/'
                // Find the closing tag
                char* closingTagStart = (char*)pos;
                while (*pos && *pos != '>') {
                    pos++;
                }
                char closingTag[MAX_TAG_LENGTH];
                strncpy(closingTag, closingTagStart, pos - closingTagStart);
                closingTag[pos - closingTagStart] = '\0'; // Null-terminate the tag

                if (strcmp(closingTag, tag) != 0) {
                    fprintf(stderr, "Malformed XML: closing tag '%s' does not match opening tag '%s'\n", closingTag, tag);
                    return;
                }

                // Skip the closing bracket
                if (*pos == '>') pos++;
                else {
                    fprintf(stderr, "Malformed XML: expected '>' for closing tag but found '%c'\n", *pos);
                    return;
                }
            }
        }

        // Add the parsed XML element to the linked list
        Node* newNode = createNode(tag, content);
        newNode->next = *head;
        *head = newNode;
    }
}

int main() {
    const char* xmlData = "<note><to>Tove</to><from>Jani</from><heading>Reminder</heading><body>Don't forget me this weekend!</body></note>";
    Node* head = NULL;

    parseXML(xmlData, &head);
    printList(head);
    freeList(head);

    return 0;
}