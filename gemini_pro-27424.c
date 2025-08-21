//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Declare the XML parser structure
typedef struct xml_parser {
    char *input;
    char *current;
    char *end;
} xml_parser;

// Initialize the XML parser
void xml_parser_init(xml_parser *parser, char *input) {
    parser->input = input;
    parser->current = input;
    parser->end = input + strlen(input);
}

// Check if the parser has reached the end of the input
int xml_parser_eof(xml_parser *parser) {
    return parser->current >= parser->end;
}

// Get the next character from the input
char xml_parser_getc(xml_parser *parser) {
    if (xml_parser_eof(parser)) {
        return '\0';
    } else {
        return *parser->current++;
    }
}

// Unget the last character from the input
void xml_parser_ungetc(xml_parser *parser) {
    if (parser->current > parser->input) {
        parser->current--;
    }
}

// Skip whitespace
void xml_parser_skip_whitespace(xml_parser *parser) {
    while (!xml_parser_eof(parser)) {
        char c = xml_parser_getc(parser);
        if (!isspace(c)) {
            xml_parser_ungetc(parser);
            break;
        }
    }
}

// Parse an XML tag
char *xml_parser_parse_tag(xml_parser *parser) {
    xml_parser_skip_whitespace(parser);
    if (xml_parser_getc(parser) != '<') {
        return NULL;
    }
    char *start = parser->current;
    while (!xml_parser_eof(parser)) {
        char c = xml_parser_getc(parser);
        if (c == '>') {
            *parser->current = '\0';
            return start;
        }
    }
    return NULL;
}

// Parse an XML attribute
char *xml_parser_parse_attribute(xml_parser *parser) {
    xml_parser_skip_whitespace(parser);
    if (xml_parser_getc(parser) != '=') {
        return NULL;
    }
    xml_parser_getc(parser); // Skip the '=' sign
    char *start = parser->current;
    while (!xml_parser_eof(parser)) {
        char c = xml_parser_getc(parser);
        if (c == '"' || c == '\'') {
            *parser->current = '\0';
            return start;
        }
    }
    return NULL;
}

// Parse an XML element
void xml_parser_parse_element(xml_parser *parser) {
    char *tag = xml_parser_parse_tag(parser);
    if (tag == NULL) {
        return;
    }
    printf("Tag: %s\n", tag);
    while (!xml_parser_eof(parser)) {
        char c = xml_parser_getc(parser);
        if (c == '<') {
            xml_parser_ungetc(parser);
            char *attribute = xml_parser_parse_attribute(parser);
            if (attribute != NULL) {
                printf("Attribute: %s\n", attribute);
            }
        } else if (c == '>') {
            break;
        } else {
            printf("Element data: %c\n", c);
        }
    }
}

// Parse an XML document
void xml_parser_parse(xml_parser *parser) {
    while (!xml_parser_eof(parser)) {
        xml_parser_parse_element(parser);
    }
}

int main() {
    // Create the XML parser
    xml_parser parser;
    xml_parser_init(&parser, "<html><head><title>Hello, world!</title></head><body><h1>Hello, world!</h1></body></html>");

    // Parse the XML document
    xml_parser_parse(&parser);

    return 0;
}