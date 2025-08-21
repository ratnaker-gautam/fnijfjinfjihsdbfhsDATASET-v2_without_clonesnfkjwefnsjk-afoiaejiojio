//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_TAG_NAME 256
#define MAX_VALUE_SIZE 512

typedef struct Element {
    char tagName[MAX_TAG_NAME];
    char value[MAX_VALUE_SIZE];
    struct Element* next;
} Element;

Element* createElement(const char* tagName, const char* value) {
    Element* newElement = (Element*)malloc(sizeof(Element));
    if (newElement == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newElement->tagName, tagName, MAX_TAG_NAME);
    strncpy(newElement->value, value, MAX_VALUE_SIZE);
    newElement->next = NULL;
    return newElement;
}

void freeElements(Element* head) {
    Element* current = head;
    Element* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

Element* parseXML(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return NULL;
    }

    char buffer[MAX_BUFFER];
    Element* head = NULL;
    Element* tail = NULL;

    while (fgets(buffer, sizeof(buffer), file)) {
        char tagName[MAX_TAG_NAME];
        char value[MAX_VALUE_SIZE];

        // Attempt to capture elements in format: <tagName>value</tagName>
        if (sscanf(buffer, " <%[^>]> %[^\n] </%[^>]> ", tagName, value) == 3) {
            Element* newElement = createElement(tagName, value);

            if (head == NULL) {
                head = newElement;
                tail = newElement;
            } else {
                tail->next = newElement;
                tail = newElement;
            }
        }
    }

    fclose(file);
    return head;
}

void printElements(Element* head) {
    Element* current = head;
    while (current != NULL) {
        printf("Tag: %s, Value: %s\n", current->tagName, current->value);
        current = current->next;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Element* elements = parseXML(argv[1]);
    if (elements == NULL) {
        return EXIT_FAILURE;
    }

    printElements(elements);
    freeElements(elements);
    
    return EXIT_SUCCESS;
}