//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 128

typedef struct {
    char name[64];
    char attributes[256];
    char value[512];
} Tag;

typedef struct {
    Tag tags[MAX_NUM_TAGS];
    int tagCount;
} XMLDocument;

void initializeXMLDocument(XMLDocument *doc) {
    doc->tagCount = 0;
}

void parseLine(char *line, XMLDocument *doc) {
    char *startTag = strstr(line, "<");
    char *endTag = strstr(startTag, ">");

    if (startTag && endTag) {
        // Fill the tag's name
        sscanf(startTag, "<%s", doc->tags[doc->tagCount].name);
        
        // Extract attributes if they exist
        char *attrStart = startTag + strlen(doc->tags[doc->tagCount].name) + 1;
        char *attrEnd = strstr(attrStart, ">");
        if (attrEnd && attrEnd > attrStart) {
            strncpy(doc->tags[doc->tagCount].attributes, attrStart, attrEnd - attrStart);
            doc->tags[doc->tagCount].attributes[attrEnd - attrStart] = '\0';
        } else {
            doc->tags[doc->tagCount].attributes[0] = '\0';
        }

        // Find self-closing tag or value inside tags
        if (strstr(line, "/>")) {
            strcpy(doc->tags[doc->tagCount].value, "");
        } else {
            char *valueStart = endTag + 1;
            char *closingTag = strstr(valueStart, doc->tags[doc->tagCount].name);
            if (closingTag && closingTag > valueStart) {
                strncpy(doc->tags[doc->tagCount].value, valueStart, closingTag - valueStart);
                doc->tags[doc->tagCount].value[closingTag - valueStart] = '\0';
            } else {
                strcpy(doc->tags[doc->tagCount].value, "");
            }
        }

        doc->tagCount++;
    }
}

void printXMLDocument(XMLDocument *doc) {
    for (int i = 0; i < doc->tagCount; i++) {
        printf("Tag Name: %s\n", doc->tags[i].name);
        printf("Attributes: %s\n", doc->tags[i].attributes);
        printf("Value: %s\n", doc->tags[i].value);
        printf("---------------------------------------\n");
    }
}

void readXMLFile(const char *filename, XMLDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '<') { // Only parse lines that seem to be tags
            parseLine(line, doc);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xml-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XMLDocument doc;
    initializeXMLDocument(&doc);
    
    readXMLFile(argv[1], &doc);
    
    printf("Parsed XML Document:\n");
    printXMLDocument(&doc);
    
    return EXIT_SUCCESS;
}