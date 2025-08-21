//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_ELEMENTS 100
#define MAX_TAG_NAME 50

typedef struct {
    char tagName[MAX_TAG_NAME];
    char attributes[MAX_BUFFER_SIZE];
    char content[MAX_BUFFER_SIZE];
} XElement;

typedef struct {
    XElement elements[MAX_ELEMENTS];
    int count;
} XMLDocument;

void trimWhitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
}

void parseElement(const char *line, XMLDocument *doc) {
    XElement element;
    char *tagStart = strchr(line, '<');
    char *tagEnd = strchr(line, '>');

    if (tagStart == NULL || tagEnd == NULL || tagStart > tagEnd) {
        fprintf(stderr, "Error: Malformed XML tag in line: %s\n", line);
        return;
    }

    size_t tagNameLength = tagEnd - tagStart - 1;
    if (tagNameLength >= MAX_TAG_NAME) {
        fprintf(stderr, "Error: Tag name too long in line: %s\n", line);
        return;
    }
    
    strncpy(element.tagName, tagStart + 1, tagNameLength);
    element.tagName[tagNameLength] = '\0';

    char *attributesStart = strchr(line, ' ');
    if (attributesStart && attributesStart < tagEnd) {
        strncpy(element.attributes, attributesStart + 1, tagEnd - attributesStart - 1);
        element.attributes[tagEnd - attributesStart - 1] = '\0';
    } else {
        element.attributes[0] = '\0';
    }

    char *contentStart = tagEnd + 1;
    trimWhitespace(contentStart);
    strncpy(element.content, contentStart, MAX_BUFFER_SIZE);
    element.content[MAX_BUFFER_SIZE - 1] = '\0'; // buffer protection

    doc->elements[doc->count++] = element;
}

void parseXML(const char *filename, XMLDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_BUFFER_SIZE];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n' || line[0] == '\r') continue; // ignore empty lines
        parseElement(line, doc);
    }

    fclose(file);
}

void printXMLDocument(const XMLDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        printf("Element %d:\n", i + 1);
        printf("Tag Name: %s\n", doc->elements[i].tagName);
        printf("Attributes: %s\n", doc->elements[i].attributes);
        printf("Content: %s\n", doc->elements[i].content);
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XMLDocument doc;
    doc.count = 0;

    parseXML(argv[1], &doc);
    printXMLDocument(&doc);

    return EXIT_SUCCESS;
}