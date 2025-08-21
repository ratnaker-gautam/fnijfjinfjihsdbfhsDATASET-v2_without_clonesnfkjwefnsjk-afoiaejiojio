//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: visionary
// Embark on an XML Expedition with Our Visionary Parser

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our Dynamic Duo: Tag and Value
typedef struct {
    char *tag;
    char *value;
    struct XMLNode *parent;
    struct XMLNode *firstChild;
    struct XMLNode *nextSibling;
} XMLNode;

// The Genesis of Our XML Tree
XMLNode *createXMLNode(char *tag, char *value) {
    XMLNode *node = malloc(sizeof(XMLNode));
    node->tag = tag;
    node->value = value;
    node->parent = NULL;
    node->firstChild = NULL;
    node->nextSibling = NULL;
    return node;
}

// Unveiling the XML Structure
void printXMLNode(XMLNode *node) {
    printf("<%s>", node->tag);
    if (node->value) {
        printf("%s", node->value);
    }
    XMLNode *child = node->firstChild;
    while (child) {
        printXMLNode(child);
        child = child->nextSibling;
    }
    printf("</%s>\n", node->tag);
}

// Parsing the Encrypted Scrolls
int parseXML(char *buffer, XMLNode **root) {
    int length = strlen(buffer);
    int pos = 0;
    XMLNode *currentNode = NULL;
    XMLNode *parentStack[100];
    int stackSize = 0;

    // Our XML Adventure Begins
    while (pos < length) {
        char c = buffer[pos];

        // Spotting the Start of a Tag
        if (c == '<') {
            char *tag = malloc(100);
            int tagLength = 0;
            
            // Unraveling the Tag's Name
            pos++;
            while (buffer[pos] != '>' && pos < length) {
                tag[tagLength] = buffer[pos];
                tagLength++;
                pos++;
            }
            tag[tagLength] = '\0';

            // Determining if It's a Closing Tag
            if (buffer[pos] == '/') {
                pos++;
                while (buffer[pos] != '>' && pos < length) {
                    pos++;
                }
                if (currentNode->parent) {
                    currentNode = currentNode->parent;
                    stackSize--;
                }
                free(tag);
            }
            else {
                // Decoding the Tag's Value
                int valueLength = 0;
                char *value = malloc(100);
                pos++;
                while (buffer[pos] != '<' && pos < length) {
                    value[valueLength] = buffer[pos];
                    valueLength++;
                    pos++;
                }
                value[valueLength] = '\0';

                // Creating the Node and Nurturing the XML Tree
                XMLNode *newNode = createXMLNode(tag, value);
                if (!currentNode) {
                    *root = newNode;
                }
                else {
                    newNode->parent = currentNode;
                    if (currentNode->firstChild) {
                        XMLNode *child = currentNode->firstChild;
                        while (child->nextSibling) {
                            child = child->nextSibling;
                        }
                        child->nextSibling = newNode;
                    }
                    else {
                        currentNode->firstChild = newNode;
                    }
                }
                currentNode = newNode;
                parentStack[stackSize++] = currentNode;
                free(tag);
            }
        }
        pos++;
    }
    return 0;
}

// A Test to Behold
int main() {
    // Our Mysterious XML Scroll
    char *xml = "<book><title>The Hitchhiker's Guide to the Galaxy</title><author>Douglas Adams</author></book>";

    // Summoning Our XML Wizard
    XMLNode *root = NULL;
    parseXML(xml, &root);

    // Unveiling the Secrets of the Scroll
    printXMLNode(root);

    // Farewell, Dear XML Explorer
    return 0;
}