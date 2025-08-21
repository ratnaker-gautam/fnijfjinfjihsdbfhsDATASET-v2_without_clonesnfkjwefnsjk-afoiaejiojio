//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAGS 100
#define BUFFER_SIZE 1024

typedef struct {
    char tagName[50];
    char attributes[BUFFER_SIZE];
    char content[BUFFER_SIZE];
} XMLNode;

typedef struct {
    XMLNode nodes[MAX_TAGS];
    int count;
} XMLDocument;

void initializeXMLDocument(XMLDocument *doc) {
    doc->count = 0;
}

void parseXMLLine(XMLDocument *doc, const char *line) {
    char *tagStart = strchr(line, '<');
    char *tagEnd = strchr(line, '>');

    if (tagStart && tagEnd) {
        size_t tagLength = tagEnd - tagStart - 1;
        strncpy(doc->nodes[doc->count].tagName, tagStart + 1, tagLength);
        doc->nodes[doc->count].tagName[tagLength] = '\0';
        
        char *contentStart = tagEnd + 1;
        char *contentEnd = strstr(contentStart, "</");
        if (contentEnd) {
            size_t contentLength = contentEnd - contentStart;
            strncpy(doc->nodes[doc->count].content, contentStart, contentLength);
            doc->nodes[doc->count].content[contentLength] = '\0';

            // For simplicity, we'll assume no attributes in this example
            strcpy(doc->nodes[doc->count].attributes, "No Attributes");
            doc->count++;
        }
    }
}

void displayXMLDocument(const XMLDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        printf("Tag: %s\n", doc->nodes[i].tagName);
        printf("Attributes: %s\n", doc->nodes[i].attributes);
        printf("Content: %s\n\n", doc->nodes[i].content);
    }
}

int main() {
    XMLDocument doc;
    initializeXMLDocument(&doc);
    
    const char *xmlContent[] = {
        "<note>",
        "<to>Tove</to>",
        "<from>Jani</from>",
        "<heading>Reminder</heading>",
        "<body>Don't forget me this weekend!</body>",
        "</note>"
    };
    
    for (int i = 0; i < sizeof(xmlContent) / sizeof(xmlContent[0]); i++) {
        parseXMLLine(&doc, xmlContent[i]);
    }
    
    printf("Parsed XML Document:\n\n");
    displayXMLDocument(&doc);
    
    return 0;
}