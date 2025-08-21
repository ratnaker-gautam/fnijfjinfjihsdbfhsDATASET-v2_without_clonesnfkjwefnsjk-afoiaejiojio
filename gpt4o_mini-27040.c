//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *tag;
    char *value;
} XMLNode;

XMLNode* createNode(const char *tag, const char *value) {
    XMLNode *node = (XMLNode *)malloc(sizeof(XMLNode));
    node->tag = strdup(tag);
    node->value = strdup(value);
    return node;
}

void freeNode(XMLNode *node) {
    if (node) {
        free(node->tag);
        free(node->value);
        free(node);
    }
}

void parseXML(const char *xml, XMLNode **nodes, int *count) {
    const char *ptr = xml;
    char tag[128];
    char value[256];

    *count = 0;

    while (*ptr) {
        // Find the opening tag
        if (*ptr == '<') {
            const char *tagStart = ptr + 1; // move past '<'
            const char *tagEnd = strchr(tagStart, '>');
            if (!tagEnd) break;

            // Extracting the tag name
            int tagLength = tagEnd - tagStart;
            strncpy(tag, tagStart, tagLength);
            tag[tagLength] = '\0';

            // Move pointer past closing '>'
            ptr = tagEnd + 1;

            // Find the opening value
            const char *valueStart = strchr(ptr, '<');
            if (!valueStart) break;

            // Extract the value
            int valueLength = valueStart - ptr;
            strncpy(value, ptr, valueLength);
            value[valueLength] = '\0';

            // Create node and store it
            nodes[*count] = createNode(tag, value);
            (*count)++;

            // Move pointer to the next part of XML after this value
            ptr = valueStart;
        } else {
            ptr++;
        }
    }
}

void printXMLNodes(XMLNode **nodes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Tag: %s, Value: %s\n", nodes[i]->tag, nodes[i]->value);
    }
}

void freeXMLNodes(XMLNode **nodes, int count) {
    for (int i = 0; i < count; i++) {
        freeNode(nodes[i]);
    }
}

int main() {
    const char *xmlData = "<name>John Doe</name><age>30</age><city>New York</city>";
    XMLNode *nodes[128]; // You'll need to adjust size based on your expected XML size
    int count = 0;

    parseXML(xmlData, nodes, &count);
    printXMLNodes(nodes, count);
    freeXMLNodes(nodes, count);

    return 0;
}