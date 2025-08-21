//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_STRING_LEN 256

typedef struct {
    char tagName[MAX_STRING_LEN];
    char content[MAX_STRING_LEN];
} XmlElement;

typedef struct {
    XmlElement elements[MAX_ELEMENTS];
    int count;
} XmlDocument;

void parseXmlFile(const char *filename, XmlDocument *doc);
void trimWhitespace(char *str);
void printXmlDocument(const XmlDocument *doc);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <xmlfile>\n", argv[0]);
        return 1;
    }

    XmlDocument doc;
    doc.count = 0;

    parseXmlFile(argv[1], &doc);
    printXmlDocument(&doc);

    return 0;
}

void parseXmlFile(const char *filename, XmlDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    char buffer[MAX_STRING_LEN];
    while (fgets(buffer, sizeof(buffer), file)) {
        char *startTag = strchr(buffer, '<');
        char *endTag = strchr(buffer, '>');
        if (startTag && endTag && endTag > startTag) {
            *endTag = '\0'; // Terminate the string at the end of the tag
            
            // Extract tag name
            char tagName[MAX_STRING_LEN] = {0};
            sscanf(startTag + 1, "%s", tagName);
            trimWhitespace(tagName);

            // Check for end of file or end of line closing the tag
            char *contentStart = endTag + 1;
            char *contentEnd = strchr(contentStart, '<');
            if (contentEnd) {
                // Extract content between the tags
                char content[MAX_STRING_LEN] = {0};
                strncpy(content, contentStart, contentEnd - contentStart);
                trimWhitespace(content);

                // Store the tag name and content
                if (doc->count < MAX_ELEMENTS) {
                    strncpy(doc->elements[doc->count].tagName, tagName, MAX_STRING_LEN);
                    strncpy(doc->elements[doc->count].content, content, MAX_STRING_LEN);
                    doc->count++;
                }
            }
        }
    }
    fclose(file);
}

void trimWhitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++; // Leading space
    if (*str == 0) return; // All spaces

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; // Trailing space
    *(end + 1) = '\0'; // Null terminate string
}

void printXmlDocument(const XmlDocument *doc) {
    printf("Parsed XML Document:\n");
    for (int i = 0; i < doc->count; i++) {
        printf("Tag: <%s> Content: \"%s\"\n", doc->elements[i].tagName, doc->elements[i].content);
    }
}