//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_CONTENT_LENGTH 256
#define MAX_TAGS 50

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} XmlTag;

typedef struct {
    XmlTag tags[MAX_TAGS];
    int count;
} XmlDocument;

void initXmlDocument(XmlDocument *doc) {
    doc->count = 0;
}

void addTag(XmlDocument *doc, const char *tag, const char *content) {
    if (doc->count < MAX_TAGS) {
        strncpy(doc->tags[doc->count].tag, tag, MAX_TAG_LENGTH);
        strncpy(doc->tags[doc->count].content, content, MAX_CONTENT_LENGTH);
        doc->count++;
    } else {
        printf("Maximum number of tags reached.\n");
    }
}

void parseXml(const char *xml, XmlDocument *doc) {
    const char *currentPos = xml;
    char tag[MAX_TAG_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (*currentPos) {
        // Find the opening tag
        if (*currentPos == '<') {
            currentPos++;
            char *tagStart = tag;
            while (*currentPos && *currentPos != '>' && *currentPos != ' ') {
                *tagStart++ = *currentPos++;
            }
            *tagStart = '\0'; // Null terminate the tag

            // Skip to the content
            while (*currentPos && *currentPos != '>') {
                currentPos++;
            }
            if (*currentPos) {
                currentPos++; // Skip '>'
                char *contentStart = content;
                while (*currentPos && *currentPos != '<') {
                    *contentStart++ = *currentPos++;
                }
                *contentStart = '\0'; // Null terminate the content
                
                addTag(doc, tag, content);
            }
        }
        currentPos++;
    }
}

void printXmlDocument(const XmlDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        printf("Tag: %s\n", doc->tags[i].tag);
        printf("Content: %s\n", doc->tags[i].content);
    }
}

int main() {
    const char *xmlInput = "<greeting>Hello, World!</greeting><farewell>Goodbye!</farewell>";
    XmlDocument document;

    initXmlDocument(&document);
    parseXml(xmlInput, &document);
    printXmlDocument(&document);

    return 0;
}