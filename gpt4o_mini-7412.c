//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 2048

typedef struct {
    char tag[50];
    char content[BUFFER_SIZE];
} XMLElement;

void parseXML(const char *fileName);
void extractElement(const char *line, XMLElement *element);
void displayElement(const XMLElement *element);
void processFile(const char *fileName);
void readLine(FILE *file, char *buffer, size_t size);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseXML(argv[1]);
    return EXIT_SUCCESS;
}

void parseXML(const char *fileName) {
    printf("Parsing XML file: %s\n", fileName);
    processFile(fileName);
}

void processFile(const char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    char line[BUFFER_SIZE];
    XMLElement element;
    
    while (fgets(line, sizeof(line), file)) {
        extractElement(line, &element);
        displayElement(&element);
    }

    fclose(file);
}

void extractElement(const char *line, XMLElement *element) {
    char *startTag = strstr(line, "<");
    char *endTag = strstr(line, ">");
    if (startTag && endTag && startTag < endTag) {
        size_t tagLength = endTag - startTag - 1;
        strncpy(element->tag, startTag + 1, tagLength);
        element->tag[tagLength] = '\0';

        char *contentStart = endTag + 1;
        char *contentEnd = strstr(contentStart, "<");
        if (contentEnd) {
            size_t contentLength = contentEnd - contentStart;
            strncpy(element->content, contentStart, contentLength);
            element->content[contentLength] = '\0';
        } else {
            strcpy(element->content, "No content");
        }
    } else {
        strcpy(element->tag, "Invalid");
        strcpy(element->content, "Invalid");
    }
}

void displayElement(const XMLElement *element) {
    if (strcmp(element->tag, "Invalid") != 0) {
        printf("Tag: %s, Content: %s\n", element->tag, element->content);
    }
}