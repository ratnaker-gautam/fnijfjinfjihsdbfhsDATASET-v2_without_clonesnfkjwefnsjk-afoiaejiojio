//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} XmlElement;

typedef struct {
    XmlElement elements[MAX_ELEMENTS];
    int count;
} XmlDocument;

void initXmlDocument(XmlDocument *doc) {
    doc->count = 0;
}

void addElement(XmlDocument *doc, const char *name, const char *value) {
    if (doc->count < MAX_ELEMENTS) {
        strncpy(doc->elements[doc->count].name, name, MAX_NAME_LENGTH);
        strncpy(doc->elements[doc->count].value, value, MAX_VALUE_LENGTH);
        doc->count++;
    } else {
        printf("Oops! Maximum elements reached. Can't add more!\n");
    }
}

void parseXml(const char *filename, XmlDocument *doc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char *start, *end;
        // Find opening tag
        if ((start = strstr(line, "<")) && (end = strstr(line, ">"))) {
            int name_length = end - start - 1;
            char elementName[MAX_NAME_LENGTH];
            strncpy(elementName, start + 1, name_length - 1);
            elementName[name_length - 1] = '\0'; // Null-termination

            // Find closing tag
            if ((start = strstr(end, "<")) && (end = strstr(start, ">"))) {
                int value_length = end - start - 1;
                char elementValue[MAX_VALUE_LENGTH];
                strncpy(elementValue, start + 1, value_length - 1);
                elementValue[value_length - 1] = '\0'; // Null-termination

                // Add to document
                addElement(doc, elementName, elementValue);
            }
        }
    }
    fclose(file);
    printf("Hooray! XML parsing complete! 🎉\n");
}

void printXmlDocument(const XmlDocument *doc) {
    printf("\n🌟 Parsed XML Document 🌟\n");
    for (int i = 0; i < doc->count; i++) {
        printf("Element: <%s>, Value: \"%s\"\n", doc->elements[i].name, doc->elements[i].value);
    }
}

int main() {
    XmlDocument doc;

    initXmlDocument(&doc);
    
    const char *filename = "example.xml"; // Change this to your XML file name
    printf("✨ Starting the XML parsing adventure in '%s'! ✨\n", filename);

    parseXml(filename, &doc);
    printXmlDocument(&doc);

    return 0;
}