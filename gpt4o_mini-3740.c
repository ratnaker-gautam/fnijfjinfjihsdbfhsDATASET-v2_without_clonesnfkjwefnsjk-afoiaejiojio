//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 256

// Function to read the file line by line
void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line);
    }

    fclose(file);
}

// Function to parse a single line of XML
void parse_line(const char *line) {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_LINE_LENGTH];
    
    // Check for start tags
    if (sscanf(line, " <%[^>]>", tag) == 1) {
        // Start of a tag
        printf("Start tag found: <%s>\n", tag);
    } 
    // Check for end tags
    else if (sscanf(line, " </%[^>]>", tag) == 1) {
        // End of a tag
        printf("End tag found: </%s>\n", tag);
    } 
    // Check for content within a tag
    else if (sscanf(line, " %[^<]>", value) == 1) {
        // Content found
        printf("Text content found: %s\n", value);
    }
}

// Function to parse XML from a given file name
void parse_xml(const char *filename) {
    printf("Parsing XML file: %s\n", filename);
    read_file(filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    parse_xml(filename);

    return EXIT_SUCCESS;
}