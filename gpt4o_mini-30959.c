//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_CONTENT_LENGTH 1024

typedef struct XMLNode {
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    struct XMLNode* next;
} XMLNode;

void trimWhitespace(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) {
        *str = '\0';
        return;
    }

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
}

XMLNode* createNode(const char* tag, const char* content) {
    XMLNode* node = (XMLNode*)malloc(sizeof(XMLNode));
    if(node == NULL){
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    strncpy(node->tag, tag, MAX_TAG_LENGTH);
    strncpy(node->content, content, MAX_CONTENT_LENGTH);
    node->next = NULL;
    return node;
}

void appendNode(XMLNode** head, XMLNode* new_node) {
    if(*head == NULL) {
        *head = new_node;
    } else {
        XMLNode* temp = *head;
        while(temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void freeList(XMLNode* head) {
    XMLNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void parseXML(const char* filename, XMLNode** head) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(1);
    }

    char line[2048];
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int inTag = 0;

    while (fgets(line, sizeof(line), file)) {
        trimWhitespace(line);
        char* startTag = strstr(line, "<");
        char* endTag = strstr(line, ">");
        
        if (startTag && endTag && startTag < endTag) {
            strncpy(tag, startTag + 1, endTag - startTag - 1);
            tag[endTag - startTag - 1] = '\0';
            inTag = 1;
        } else if (inTag && endTag) {
            strncpy(content, line, sizeof(line));
            content[endTag - line] = '\0';
            trimWhitespace(content);
            appendNode(head, createNode(tag, content));

            inTag = 0; // Reset the flag for the next pair
        }
    }

    fclose(file);
}

void printXMLList(XMLNode* head) {
    while (head != NULL) {
        printf("Tag: %s, Content: %s\n", head->tag, head->content);
        head = head->next;
    }
}

int main(int argc, char* argv[]) {
    if(argc != 2) {
        fprintf(stderr, "Usage: %s <XML file>\n", argv[0]);
        return 1;
    }

    XMLNode* head = NULL;

    parseXML(argv[1], &head);
    printXMLList(head);
    freeList(head);

    return 0;
}