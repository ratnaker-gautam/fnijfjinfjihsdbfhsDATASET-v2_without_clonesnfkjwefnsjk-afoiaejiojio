//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ELEMENTS 100

typedef struct {
    char name[50];
    char value[100];
} XmlElement;

typedef struct {
    XmlElement elements[MAX_ELEMENTS];
    int count;
} XmlParser;

// Function to initialize the XML parser
void init_parser(XmlParser *parser) {
    parser->count = 0;
}

// Function to add an XML element to the parser
void add_element(XmlParser *parser, const char *name, const char *value) {
    if (parser->count < MAX_ELEMENTS) {
        strcpy(parser->elements[parser->count].name, name);
        strcpy(parser->elements[parser->count].value, value);
        parser->count++;
    } else {
        printf("Maximum number of elements reached!\n");
    }
}

// Function to parse a line of XML
void parse_line(XmlParser *parser, const char *line) {
    char name[50], value[100];
    int read_count = sscanf(line, "<%49[^>]>%99[^<]</%49[^>]", name, value, name);
    if (read_count == 3) {
        add_element(parser, name, value);
    }
}

// Function to print parsed XML elements
void print_elements(const XmlParser *parser) {
    for (int i = 0; i < parser->count; i++) {
        printf("Element: %s, Value: %s\n", parser->elements[i].name, parser->elements[i].value);
    }
}

// Function to load and parse an XML file
void load_xml_file(XmlParser *parser, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(parser, line);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    XmlParser parser;
    init_parser(&parser);
    load_xml_file(&parser, argv[1]);
    
    printf("Parsed XML Elements:\n");
    print_elements(&parser);

    return EXIT_SUCCESS;
}