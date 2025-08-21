//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 100
#define MAX_TAG_CONTENT 256

typedef struct Tag {
    char name[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
    struct Tag* next;
} Tag;

Tag* createTag(const char* name, const char* content) {
    Tag* newTag = (Tag*)malloc(sizeof(Tag));
    if (!newTag) {
        fprintf(stderr, "Memory allocation for new tag failed!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newTag->name, name, MAX_TAG_NAME);
    strncpy(newTag->content, content, MAX_TAG_CONTENT);
    newTag->next = NULL;
    return newTag;
}

void freeTags(Tag* head) {
    Tag* current = head;
    Tag* temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
}

void printTags(Tag* head) {
    Tag* current = head;
    while (current != NULL) {
        printf("Tag Name: %s\n", current->name);
        printf("Content: %s\n\n", current->content);
        current = current->next;
    }
}

Tag* parseXML(const char* xml) {
    Tag* head = NULL;
    Tag* tail = NULL;

    const char* ptr = xml;
    while (*ptr) {
        if (*ptr == '<') {
            ptr++; // move past '<'
            char tagName[MAX_TAG_NAME];
            char tagContent[MAX_TAG_CONTENT] = "";
            sscanf(ptr, "%99s", tagName);
            ptr += strlen(tagName);
            while (*ptr && *ptr != '>') 
                ptr++;
            ptr++; // move past '>'

            // Fetch content until the next '<'
            while (*ptr && *ptr != '<') {
                strncat(tagContent, ptr, 1);
                ptr++;
            }

            // Create and link the tag
            Tag* newTag = createTag(tagName, tagContent);
            if (head == NULL) {
                head = newTag;
                tail = newTag;
            } else {
                tail->next = newTag;
                tail = newTag;
            }
        } else {
            ptr++;
        }
    }

    return head;
}

int main() {
    const char* xmlData =
        "<greeting>Hello, World!</greeting>"
        "<farewell>Goodbye, World!</farewell>"
        "<note>This is a note!</note>";

    printf("Parsing XML Data:\n%s\n\n", xmlData);
    Tag* parsedTags = parseXML(xmlData);
    
    printf("Parsed Tags:\n");
    printTags(parsedTags);

    freeTags(parsedTags);
    return 0;
}