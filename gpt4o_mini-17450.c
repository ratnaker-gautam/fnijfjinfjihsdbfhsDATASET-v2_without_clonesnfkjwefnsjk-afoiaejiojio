//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_XML_LENGTH 1000

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char content[MAX_XML_LENGTH];
} XmlNode;

void parseXml(const char *xml, XmlNode *node) {
    const char *tagStart = strchr(xml, '<');
    const char *tagEnd = strchr(xml, '>');
    
    if (!tagStart || !tagEnd || tagEnd < tagStart) {
        printf("Looks like we have a case of tag confusion, where'd the tags go?\n");
        return;
    }

    // Extract the tag
    strncpy(node->tag, tagStart + 1, tagEnd - tagStart - 1);
    node->tag[tagEnd - tagStart - 1] = '\0';

    // Find the content
    const char *contentStart = tagEnd + 1;
    const char *contentEnd = strstr(contentStart, tagStart);
    
    if (!contentEnd) {
        printf("Oh no! The content has vanished like my will to do laundry.\n");
        return;
    }

    // Extract the content
    strncpy(node->content, contentStart, contentEnd - contentStart);
    node->content[contentEnd - contentStart] = '\0';
}

void printXmlNode(XmlNode node) {
    printf("Tag: %s\n", node.tag);
    printf("Content: %s\n\n", node.content);
}

int main() {
    const char *xmlInput = "<funnyTag>Why do programmers prefer dark mode?</funnyTag><anotherTag>Because light attracts bugs!</anotherTag>";
    XmlNode node;

    printf("Let's parse this hilarious XML!\n\n");

    // Parsing the first tag
    parseXml(xmlInput, &node);
    printXmlNode(node);

    // Move the input to the second tag
    const char *nextTagStart = strstr(xmlInput, "<anotherTag>");
    if (nextTagStart) {
        parseXml(nextTagStart, &node);
        printXmlNode(node);
    } else {
        printf("Oops! Couldn't find another tag. It's like searching for my motivation!\n");
    }

    return 0;
}