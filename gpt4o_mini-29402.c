//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 64
#define MAX_VALUE_LENGTH 256
#define MAX_XML_LENGTH 1024

typedef struct Tag {
    char name[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct Tag *next;
} Tag;

typedef struct XMLParser {
    char xml[MAX_XML_LENGTH];
    Tag *head;
} XMLParser;

void init_parser(XMLParser *parser, const char *xml_input) {
    strncpy(parser->xml, xml_input, MAX_XML_LENGTH);
    parser->head = NULL;
}

Tag *create_tag(const char *name, const char *value) {
    Tag *tag = (Tag *)malloc(sizeof(Tag));
    strncpy(tag->name, name, MAX_TAG_LENGTH);
    strncpy(tag->value, value, MAX_VALUE_LENGTH);
    tag->next = NULL;
    return tag;
}

void add_tag(XMLParser *parser, const char *name, const char *value) {
    Tag *tag = create_tag(name, value);
    tag->next = parser->head;
    parser->head = tag;
}

void parse_xml(XMLParser *parser) {
    char *pos = parser->xml;
    char tag_name[MAX_TAG_LENGTH];
    char tag_value[MAX_VALUE_LENGTH];

    while (*pos) {
        if (*pos == '<') {
            pos++;
            char *tag_start = pos;
            while (*pos && *pos != '>') pos++;
            strncpy(tag_name, tag_start, pos - tag_start);
            tag_name[pos - tag_start] = '\0';

            if (!strncmp(tag_name, "/_", 2)) {
                // Ignore closing tags
                pos++;
                continue;
            }

            pos++; // Move past '>'
            char *value_start = pos;
            while (*pos && *pos != '<') pos++;
            strncpy(tag_value, value_start, pos - value_start);
            tag_value[pos - value_start] = '\0';

            add_tag(parser, tag_name, tag_value);
        }
        pos++;
    }
}

void print_tags(const XMLParser *parser) {
    Tag *current = parser->head;
    while (current) {
        printf("Tag: %s, Value: %s\n", current->name, current->value);
        current = current->next;
    }
}

void free_tags(Tag *tag) {
    while (tag) {
        Tag *temp = tag;
        tag = tag->next;
        free(temp);
    }
}

void free_parser(XMLParser *parser) {
    free_tags(parser->head);
}

int main() {
    const char *xml_data = "<item>Value1</item><item>Value2</item><nested><item>Value3</item></nested>";
    
    XMLParser parser;
    init_parser(&parser, xml_data);
    parse_xml(&parser);
    
    printf("Parsed XML Tags:\n");
    print_tags(&parser);
    
    free_parser(&parser);
    return 0;
}