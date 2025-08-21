//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *tagName;
    char **attributes;
    int attrCount;
} XmlNode;

void freeXmlNode(XmlNode *node) {
    if (node) {
        free(node->tagName);
        for (int i = 0; i < node->attrCount; ++i) {
            free(node->attributes[i]);
        }
        free(node->attributes);
        free(node);
    }
}

char* trimWhitespace(const char *str) {
    while (isspace((unsigned char)*str)) str++;
    return strdup(str);
}

XmlNode* parseXmlNode(const char* line) {
    XmlNode *node = malloc(sizeof(XmlNode));
    if (!node) {
        perror("Unable to allocate memory for XmlNode");
        return NULL;
    }

    node->tagName = NULL;
    node->attributes = NULL;
    node->attrCount = 0;

    char *tagStart = strchr(line, '<');
    char *tagEnd = strchr(line, '>');
    
    if (tagStart && tagEnd) {
        int tagLength = tagEnd - tagStart - 1;
        node->tagName = malloc(tagLength + 1);
        strncpy(node->tagName, tagStart + 1, tagLength);
        node->tagName[tagLength] = '\0';

        char *spaceChar = strchr(node->tagName, ' ');
        if (spaceChar) {
            // Found attributes
            *spaceChar = '\0';
            char *attrStr = spaceChar + 1;
            char *token = strtok(attrStr, " ");
            while (token) {
                node->attributes = realloc(node->attributes, sizeof(char*) * (node->attrCount + 1));
                node->attributes[node->attrCount++] = trimWhitespace(token);
                token = strtok(NULL, " ");
            }
        }
    }

    return node;
}

void printXmlNode(const XmlNode *node) {
    printf("Tag Name: %s\n", node->tagName);
    printf("Attributes:\n");
    for (int i = 0; i < node->attrCount; ++i) {
        printf("  - %s\n", node->attributes[i]);
    }
}

void parseXmlFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        XmlNode *node = parseXmlNode(line);
        if (node) {
            printXmlNode(node);
            freeXmlNode(node);
        }
    }

    fclose(file);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parseXmlFile(argv[1]);
    return EXIT_SUCCESS;
}