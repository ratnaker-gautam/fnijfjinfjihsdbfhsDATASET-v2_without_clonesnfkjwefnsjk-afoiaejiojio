//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 50
#define MAX_TAG_CONTENT 200
#define MAX_STACK 50

typedef struct Tag {
    char name[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
} Tag;

typedef struct Stack {
    Tag tags[MAX_STACK];
    int top;
} Stack;

// Function to initialize the stack
void initStack(Stack *s) {
    s->top = -1;
}

// Function to push a tag onto the stack
void push(Stack *s, Tag tag) {
    if (s->top < MAX_STACK - 1) {
        s->tags[++(s->top)] = tag;
    } else {
        printf("The stack is full, cannot push the tag!\n");
    }
}

// Function to pop a tag from the stack
Tag pop(Stack *s) {
    if (s->top >= 0) {
        return s->tags[(s->top)--];
    } else {
        printf("The stack is empty, cannot pop a tag!\n");
        Tag emptyTag = {"", ""};
        return emptyTag;
    }
}

// Function to peek the top tag of the stack
Tag peek(Stack *s) {
    if (s->top >= 0) {
        return s->tags[s->top];
    }
    Tag emptyTag = {"", ""};
    return emptyTag;
}

// Function to parse the XML
void parseXML(const char *xml) {
    Stack stack;
    initStack(&stack);
    char *ptr = (char *)xml;
    char tagName[MAX_TAG_NAME];
    char tagContent[MAX_TAG_CONTENT];
    int i = 0;

    while (*ptr) {
        // Detect start tag
        if (*ptr == '<' && *(ptr + 1) != '/') {
            ptr++;
            // Extract tag name
            while (*ptr != '>' && *ptr != ' ' && *ptr) {
                tagName[i++] = *ptr++;
            }
            tagName[i] = '\0'; // Null-terminate the tag name
            i = 0;

            // Create and push the tag
            Tag newTag;
            strcpy(newTag.name, tagName);
            newTag.content[0] = '\0'; // Empty content
            push(&stack, newTag);
            
            // Check for self-closing tag
            if (*(ptr - 1) == '/') {
                ptr++; // Move past the closing tag
                continue;
            }
        }

        // Detect end tag
        if (*ptr == '<' && *(ptr + 1) == '/') {
            ptr += 2; // Skip "</"
            // Extract tag name
            while (*ptr != '>' && *ptr) {
                tagName[i++] = *ptr++;
            }
            tagName[i] = '\0'; // Null-terminate the end tag name
            i = 0;

            Tag poppedTag = pop(&stack);
            if (strcmp(poppedTag.name, tagName) != 0) {
                printf("Error: Tag <%s> does not match with <%s>\n", tagName, poppedTag.name);
            }
            ptr++; // Move past '>'
            continue;
        }

        // Extracting content
        if (peek(&stack).name[0] != '\0' && *ptr != '<') {
            while (*ptr && *ptr != '<') {
                strncat(peek(&stack).content, ptr, 1);
                ptr++;
            }
        }
    }

    // Display remaining tags in stack
    while (stack.top != -1) {
        Tag remainingTag = pop(&stack);
        printf("Tag Name: <%s>, Content: '%s'\n", remainingTag.name, remainingTag.content);
    }
}

int main() {
    const char *xmlData = "<book><title>The Great Adventure</title><author>Sir Arthur</author></book>";

    printf("Parsing the XML data:\n");
    parseXML(xmlData);

    return 0;
}