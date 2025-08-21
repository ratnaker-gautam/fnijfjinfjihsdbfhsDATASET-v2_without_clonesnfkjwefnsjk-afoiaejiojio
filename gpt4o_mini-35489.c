//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256
#define MAX_ELEMENTS 100

typedef struct {
    char tag[64];
    char value[BUFFER_SIZE];
    int level;
} XMLNode;

typedef struct {
    XMLNode nodes[MAX_ELEMENTS];
    int count;
} XMLDocument;

void initXMLDocument(XMLDocument *doc) {
    doc->count = 0;
}

void parseXMLLine(XMLDocument *doc, const char *line) {
    char *pos;
    int level = 0;

    // Identify the indentation level
    while (*line == ' ') {
        level++;
        line++;
    }

    // Parse opening tag
    if ((pos = strchr(line, '>')) != NULL) {
        // Extract the tag name
        char tag[64];
        int len = pos - line - 1;
        strncpy(tag, line + 1, len);
        tag[len] = '\0';

        // Store tag in document
        if (doc->count < MAX_ELEMENTS) {
            strcpy(doc->nodes[doc->count].tag, tag);
            doc->nodes[doc->count].level = level;
            doc->count++;
        }
    }

    // Parse content
    if ((pos = strrchr(line, '<')) != NULL && pos != line) {
        // Extract value inside the tag
        char value[BUFFER_SIZE];
        strncpy(value, line, pos - line);
        value[pos - line] = '\0';
        
        // Store value in document
        if (doc->count > 0) {
            strcpy(doc->nodes[doc->count - 1].value, value);
        }
    }
}

void displayXMLDocument(const XMLDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        for (int j = 0; j < doc->nodes[i].level; j++) {
            printf("  "); // Indentation for levels
        }
        printf("<%s>%s</%s>\n", doc->nodes[i].tag, doc->nodes[i].value, doc->nodes[i].tag);
    }
}

void readXMLFile(const char *filename, XMLDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[BUFFER_SIZE];
    while (fgets(line, sizeof(line), file)) {
        parseXMLLine(doc, line);
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XMLDocument doc;
    initXMLDocument(&doc);
    readXMLFile(argv[1], &doc);
    displayXMLDocument(&doc);

    return EXIT_SUCCESS;
}