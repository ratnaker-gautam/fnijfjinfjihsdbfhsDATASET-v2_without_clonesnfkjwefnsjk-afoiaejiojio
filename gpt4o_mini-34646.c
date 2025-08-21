//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_ATTR_LENGTH 100
#define BUFFER_SIZE 1024

// Structure to hold XML element data
typedef struct {
    char tag[MAX_TAG_LENGTH];
    char attributes[MAX_ATTR_LENGTH];
    char content[BUFFER_SIZE];
} XMLElement;

// Function to initialize an XMLElement
void initElement(XMLElement* elem) {
    memset(elem->tag, 0, sizeof(elem->tag));
    memset(elem->attributes, 0, sizeof(elem->attributes));
    memset(elem->content, 0, sizeof(elem->content));
}

// Function to print an XML element
void printElement(const XMLElement* elem) {
    printf("Tag: <%s>\n", elem->tag);
    printf("Attributes: %s\n", elem->attributes);
    printf("Content: %s\n", elem->content);
}

// Function to parse a simple XML file
void parseXML(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }
    
    char buffer[BUFFER_SIZE];
    XMLElement currentElement;
    initElement(&currentElement);
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strstr(buffer, "<") != NULL) {
            char* startTag = strchr(buffer, '<') + 1;
            char* endTag = strchr(startTag, '>');
            if (endTag != NULL) {
                size_t tagLength = endTag - startTag;
                snprintf(currentElement.tag, tagLength + 1, "%s", startTag);

                // Check for attributes that might exist
                char* spacePos = strchr(currentElement.tag, ' ');
                if (spacePos != NULL) {
                    *spacePos = '\0'; // Split tag and attributes
                    snprintf(currentElement.attributes, spacePos - currentElement.tag + 1, "%s", currentElement.tag);
                    snprintf(currentElement.tag, tagLength + 1, "%s", spacePos + 1);
                }
                printf("Found a tag: <%s>\n", currentElement.tag);
            }
        } else if (strstr(buffer, "</") != NULL) {
            // End of current element, print the element
            printElement(&currentElement);
            initElement(&currentElement); // Reset for the next element
        } else {
            // Content within the tag
            strncat(currentElement.content, buffer, sizeof(currentElement.content) - strlen(currentElement.content) - 1);
        }
    }

    fclose(file);
    printf("Yay! Parsing complete! 🎉\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    printf("Welcome to the XML Parser! 🌟\n");
    parseXML(argv[1]);
    return EXIT_SUCCESS;
}