//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAGS 100

typedef struct {
    char *name;
    char *value;
} Tag;

typedef struct {
    Tag tags[MAX_TAGS];
    int count;
} XMLDocument;

void initXMLDocument(XMLDocument *doc) {
    doc->count = 0;
    for (int i = 0; i < MAX_TAGS; i++) {
        doc->tags[i].name = NULL;
        doc->tags[i].value = NULL;
    }
}

void freeXMLDocument(XMLDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        free(doc->tags[i].name);
        free(doc->tags[i].value);
    }
}

int parseLine(const char *line, XMLDocument *doc) {
    char *tagStart = strchr(line, '<');
    char *tagEnd = strchr(line, '>');
    
    if (!tagStart || !tagEnd || tagStart >= tagEnd) {
        return 0;
    }

    char *tagName = strndup(tagStart + 1, tagEnd - tagStart - 1);
    
    char *valueStart = tagEnd + 1;
    char *valueEnd = strchr(valueStart, '<');
    
    if (!valueEnd || valueEnd <= valueStart) {
        free(tagName);
        return 0;
    }

    char *value = strndup(valueStart, valueEnd - valueStart);
    if (doc->count < MAX_TAGS) {
        doc->tags[doc->count].name = tagName;
        doc->tags[doc->count].value = value;
        doc->count++;
    } else {
        free(tagName);
        free(value);
    }

    return 1;
}

void parseXMLFile(const char *filename, XMLDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Failed to open the XML file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parseLine(line, doc);
    }

    fclose(file);
}

void displayXML(const XMLDocument *doc) {
    for (int i = 0; i < doc->count; i++) {
        printf("Tag: %s, Value: %s\n", doc->tags[i].name, doc->tags[i].value);
    }
}

void apocalypticParser() {
    XMLDocument doc;
    initXMLDocument(&doc);

    const char *filename = "ruins.xml";

    parseXMLFile(filename, &doc);
    displayXML(&doc);
    freeXMLDocument(&doc);
}

int main() {
    // As the wasteland is mute, we heed not its silence.
    printf("In the ruin of civilization, we parse the remnants of history.\n");

    apocalypticParser();

    return 0;
}