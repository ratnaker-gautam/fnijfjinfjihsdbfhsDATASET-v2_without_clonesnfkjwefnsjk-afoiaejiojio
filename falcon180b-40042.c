//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_ELEMENTS 100

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Element;

typedef struct {
    Element elements[MAX_ELEMENTS];
    int num_elements;
} XMLParser;

void init_parser(XMLParser* parser) {
    parser->num_elements = 0;
}

int add_element(XMLParser* parser, char* tag, char* value) {
    if (parser->num_elements >= MAX_ELEMENTS) {
        return -1;
    }

    strcpy(parser->elements[parser->num_elements].tag, tag);
    strcpy(parser->elements[parser->num_elements].value, value);

    parser->num_elements++;
    return 0;
}

int start_element(XMLParser* parser, char* tag) {
    if (parser->num_elements >= MAX_ELEMENTS) {
        return -1;
    }

    strcpy(parser->elements[parser->num_elements].tag, tag);
    parser->num_elements++;
    return 0;
}

int end_element(XMLParser* parser) {
    if (parser->num_elements <= 0) {
        return -1;
    }

    parser->num_elements--;
    return 0;
}

int get_element(XMLParser* parser, int index, char* tag, char* value) {
    if (index < 0 || index >= parser->num_elements) {
        return -1;
    }

    strcpy(tag, parser->elements[index].tag);
    strcpy(value, parser->elements[index].value);

    return 0;
}

int main() {
    char xml_data[] = "<book><title>The Great Gatsby</title><author>F. Scott Fitzgerald</author></book>";
    XMLParser parser;

    init_parser(&parser);

    start_element(&parser, "book");
    add_element(&parser, "title", "The Great Gatsby");
    add_element(&parser, "author", "F. Scott Fitzgerald");
    end_element(&parser);

    Element element;
    int num_elements = get_element(&parser, 0, element.tag, element.value);

    printf("Title: %s\n", element.value);

    return 0;
}