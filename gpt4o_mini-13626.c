//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 50
#define MAX_TAG_CONTENT 100
#define MAX_BUFFER 1024

// Structure to represent an XML tag
typedef struct {
    char name[MAX_TAG_NAME];
    char content[MAX_TAG_CONTENT];
} XmlTag;

// Forward declarations
void parseXml(const char *filename);
void extractTagContent(const char *buffer, const char *tagName, char *outputContent);

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Curious traveler, please provide an XML file to parse! Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    parseXml(argv[1]);
    return 0;
}

void parseXml(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Alas! The XML scroll is missing. Please check the filename!\n");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER];
    while (fgets(buffer, MAX_BUFFER, file)) {
        char content[MAX_TAG_CONTENT];
        extractTagContent(buffer, "title", content);
        if (strlen(content) > 0) {
            printf("Ah-ha! Found a title: %s\n", content);
        }
        
        extractTagContent(buffer, "author", content);
        if (strlen(content) > 0) {
            printf("Great! An author revealed: %s\n", content);
        }
    }

    fclose(file);
    printf("The parsing adventure has concluded! Farewell, noble traveler.\n");
}

void extractTagContent(const char *buffer, const char *tagName, char *outputContent) {
    char startTag[MAX_TAG_NAME];
    char endTag[MAX_TAG_NAME];
    
    snprintf(startTag, sizeof(startTag), "<%s>", tagName);
    snprintf(endTag, sizeof(endTag), "</%s>", tagName);

    char *start = strstr(buffer, startTag);
    char *end = strstr(buffer, endTag);

    if (start && end && (end > start)) {
        int contentLength = end - (start + strlen(startTag));
        if (contentLength < MAX_TAG_CONTENT) {
            strncpy(outputContent, start + strlen(startTag), contentLength);
            outputContent[contentLength] = '\0'; // Null-terminate the content
        } else {
            printf("Oh no! Content too long to extract for tag: %s\n", tagName);
        }
    } else {
        outputContent[0] = '\0'; // No content found
    }
}