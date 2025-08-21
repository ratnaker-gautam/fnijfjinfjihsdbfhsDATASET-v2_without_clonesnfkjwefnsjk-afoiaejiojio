//Code Llama-13B DATASET v1.0 Category: Building a XML Parser ; Style: detailed
/*
 * A simple XML parser example in C
 *
 * This program takes an XML file as input and outputs the contents of the file in a
 * human-readable format.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the data of a XML tag
typedef struct {
    char* name;
    char* value;
} TagData;

// Function to parse a XML tag and return its data
TagData parseTag(const char* tag) {
    TagData data;
    data.name = NULL;
    data.value = NULL;

    // Extract the name of the tag
    char* name = strtok(tag, " ");
    if (name == NULL) {
        return data;
    }
    data.name = strdup(name);

    // Extract the value of the tag
    char* value = strtok(NULL, ">");
    if (value == NULL) {
        return data;
    }
    data.value = strdup(value);

    return data;
}

// Function to print the contents of a XML tag
void printTag(TagData tag) {
    printf("<%s>%s</%s>\n", tag.name, tag.value, tag.name);
}

// Function to parse a XML file and print its contents
void parseXML(const char* file) {
    // Open the file
    FILE* fp = fopen(file, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", file);
        return;
    }

    // Read the file contents
    char buffer[1024];
    while (fgets(buffer, 1024, fp) != NULL) {
        // Remove the newline character at the end of the string
        buffer[strcspn(buffer, "\n")] = '\0';

        // Check if the line starts with a tag
        if (buffer[0] == '<') {
            // Parse the tag and print its contents
            TagData tag = parseTag(buffer);
            printTag(tag);
        }
    }

    // Close the file
    fclose(fp);
}

int main(int argc, char** argv) {
    // Check if a file name was provided
    if (argc < 2) {
        printf("Usage: %s <file.xml>\n", argv[0]);
        return 1;
    }

    // Parse the XML file and print its contents
    parseXML(argv[1]);

    return 0;
}