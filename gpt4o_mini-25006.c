//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ELEMENTS 100

typedef struct Element {
    char tag[MAX_LINE_LENGTH];
    char content[MAX_LINE_LENGTH];
} Element;

typedef struct XMLDocument {
    Element elements[MAX_ELEMENTS];
    int elementCount;
} XMLDocument;

void initXMLDocument(XMLDocument *doc) {
    doc->elementCount = 0;
}

int addElement(XMLDocument *doc, const char *tag, const char *content) {
    if (doc->elementCount >= MAX_ELEMENTS) {
        fprintf(stderr, "Error: Maximum number of elements reached.\n");
        return -1;
    }
    strncpy(doc->elements[doc->elementCount].tag, tag, MAX_LINE_LENGTH - 1);
    strncpy(doc->elements[doc->elementCount].content, content, MAX_LINE_LENGTH - 1);
    doc->elementCount++;
    return 0;
}

void printXMLDocument(const XMLDocument *doc) {
    for (int i = 0; i < doc->elementCount; i++) {
        printf("<%s>%s</%s>\n", doc->elements[i].tag, doc->elements[i].content, doc->elements[i].tag);
    }
}

void trimWhitespaces(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = 0;
}

void parseLine(XMLDocument *doc, const char *line) {
    char tag[MAX_LINE_LENGTH], content[MAX_LINE_LENGTH];
    if (sscanf(line, "<%[^>]>%[^<]</%[^>]", tag, content, tag) == 3) {
        trimWhitespaces(content);
        if (addElement(doc, tag, content) != 0) {
            fprintf(stderr, "Failed to add element.\n");
        }
    } else {
        fprintf(stderr, "Error parsing line: %s\n", line);
    }
}

void parseXML(XMLDocument *doc, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        trimWhitespaces(line);
        if (strlen(line) > 0) {
            parseLine(doc, line);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return 1;
    }

    XMLDocument doc;
    initXMLDocument(&doc);
    parseXML(&doc, argv[1]);
    printXMLDocument(&doc);

    return 0;
}