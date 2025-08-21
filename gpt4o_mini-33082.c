//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_ELEMENTS 100

typedef struct {
    char tag[50];
    char content[BUFFER_SIZE];
} XmlElement;

typedef struct {
    XmlElement elements[MAX_ELEMENTS];
    int count;
} XmlDocument;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

XmlDocument parse_xml(const char *filename) {
    FILE *file = fopen(filename, "r");
    XmlDocument doc = { .count = 0 };
    char buffer[BUFFER_SIZE];
    char tag[50], content[BUFFER_SIZE];
    int in_tag = 0, content_index = 0;

    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; i < strlen(buffer); i++) {
            if (buffer[i] == '<') {
                // End of content found, save it
                if (content_index > 0) {
                    content[content_index] = '\0';
                    strncpy(doc.elements[doc.count].content, content, BUFFER_SIZE);
                    doc.count++;
                    content_index = 0;
                }
                // Read tag name
                in_tag = 1;
                memset(tag, 0, sizeof(tag));
                sscanf(&buffer[i], "<%49[^>]", tag);
            } else if (buffer[i] == '>') {
                in_tag = 0;
                // Store the tag name
                trim_whitespace(tag);
                strncpy(doc.elements[doc.count].tag, tag, 50);
                // Move to next element
                doc.count++;
                if (doc.count >= MAX_ELEMENTS) {
                    fprintf(stderr, "Maximum number of XML elements exceeded.\n");
                    fclose(file);
                    exit(EXIT_FAILURE);
                }
            } else if (!in_tag) {
                // Continue to read content
                content[content_index++] = buffer[i];
            }
        }
    }
    
    // Cleanup
    fclose(file);
    return doc;
}

void print_xml(XmlDocument doc) {
    printf("Parsed XML Elements:\n");
    for (int i = 0; i < doc.count; i++) {
        printf("Element %d:\n", i + 1);
        printf("  Tag: %s\n", doc.elements[i].tag);
        printf("  Content: %s\n", doc.elements[i].content);
    }
}

int main() {
    const char *filename = "sample.xml";
    
    // Sample XML content:
    // <greeting>Hello</greeting>
    // <farewell>Goodbye</farewell>
    
    XmlDocument doc = parse_xml(filename);
    print_xml(doc);

    return 0;
}