//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 256
#define MAX_LINE_LENGTH 1024

// Function to dynamically allocate memory for a new tag
char* createTag(const char* tagContent) {
    char* newTag = (char*)malloc(strlen(tagContent) + 1);
    if (newTag) {
        strcpy(newTag, tagContent);
    }
    return newTag;
}

// Function to parse a single line of XML
void parseLine(const char* line) {
    char tag[MAX_TAG_LENGTH];
    int i = 0, insideTag = 0;

    while (line[i] != '\0') {
        // Check for the start of a tag
        if (line[i] == '<') {
            insideTag = 1;
            i++;
            int j = 0;
            while (line[i] != '\0' && line[i] != '>') {
                tag[j++] = line[i++];
            }
            tag[j] = '\0';  // Null-terminate the tag string
            if (line[i] == '>') {
                if (j > 0) {
                    char* parsedTag = createTag(tag);
                    printf("Parsed tag: %s\n", parsedTag);
                    free(parsedTag);
                }
            }
        }
        i++;
    }
}

// Function to read an XML file and parse its content
void parseXML(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseLine(line);
    }

    fclose(file);
}

// Main function to execute the XML parser
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.xml>\n", argv[0]);
        return 1;
    }

    parseXML(argv[1]);
    return 0;
}