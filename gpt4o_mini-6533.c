//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char tagName[MAX_NAME_LENGTH];
    char attributes[MAX_ELEMENTS][MAX_NAME_LENGTH];
    char values[MAX_ELEMENTS][MAX_VALUE_LENGTH];
    int attrCount;
    int valueCount;
} XElement;

void parseXML(const char *xml, XElement *elements, int *elementCount) {
    const char *p = xml;
    char buffer[MAX_NAME_LENGTH];
    int i = 0;

    while (*p) {
        if (*p == '<') {
            p++; // Skip '<'
            if (*p == '/') {
                // End tag found
                break;
            }
            // Handle start tag
            sscanf(p, "%49s", buffer);
            strcpy(elements[i].tagName, buffer);
            elements[i].attrCount = 0;
            elements[i].valueCount = 0;
            p += strlen(buffer);

            while (*p && *p != '>') {
                if (*p == ' ') {
                    p++; // Skip whitespace
                    sscanf(p, "%49s", buffer);
                    strcpy(elements[i].attributes[elements[i].attrCount++], buffer);
                    p += strlen(buffer);
                }
            }
            p++; // Skip '>'
            // Handle the value part (if present)
            if (*p && *p != '<') {
                sscanf(p, "%99[^<]", elements[i].values[elements[i].valueCount]);
                elements[i].valueCount++;
                while (*p && *p != '<') {
                    p++;
                }
            }
            i++;
        } else {
            p++;
        }
    }
    *elementCount = i;
}

void printElements(XElement *elements, int elementCount) {
    for (int i = 0; i < elementCount; i++) {
        printf("Element: %s\n", elements[i].tagName);
        for (int j = 0; j < elements[i].attrCount; j++) {
            printf("  Attribute: %s\n", elements[i].attributes[j]);
        }
        for (int k = 0; k < elements[i].valueCount; k++) {
            printf("  Value: %s\n", elements[i].values[k]);
        }
        printf("\n");
    }
}

int main() {
    const char *xmlData =
        "<note>\n"
        "  <to>Tove</to>\n"
        "  <from>Jani</from>\n"
        "  <heading>Reminder</heading>\n"
        "  <body>Don't forget me this weekend!</body>\n"
        "</note>\n";

    XElement elements[MAX_ELEMENTS];
    int elementCount = 0;

    parseXML(xmlData, elements, &elementCount);
    printElements(elements, elementCount);

    return 0;
}