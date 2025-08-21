//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct html_tag {
    char *name;
    char *attributes;
    struct html_tag *children;
    struct html_tag *next;
};

struct html_document {
    struct html_tag *root;
};

struct html_parser {
    char *input;
    int input_length;
    int current_position;
    struct html_document *document;
};

struct html_tag *create_tag(char *name, char *attributes) {
    struct html_tag *tag = malloc(sizeof(struct html_tag));
    tag->name = strdup(name);
    tag->attributes = strdup(attributes);
    tag->children = NULL;
    tag->next = NULL;
    return tag;
}

struct html_document *create_document() {
    struct html_document *document = malloc(sizeof(struct html_document));
    document->root = NULL;
    return document;
}

struct html_parser *create_parser(char *input, int input_length) {
    struct html_parser *parser = malloc(sizeof(struct html_parser));
    parser->input = input;
    parser->input_length = input_length;
    parser->current_position = 0;
    parser->document = create_document();
    return parser;
}

void free_tag(struct html_tag *tag) {
    free(tag->name);
    free(tag->attributes);
    free(tag->children);
    free(tag->next);
    free(tag);
}

void free_document(struct html_document *document) {
    free_tag(document->root);
    free(document);
}

void free_parser(struct html_parser *parser) {
    free_document(parser->document);
    free(parser);
}

int is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int is_valid_tag_name(char *name) {
    int i;
    if (name[0] == '<' || name[0] == '>' || name[0] == '/') {
        return 0;
    }
    for (i = 0; i < strlen(name); i++) {
        if (!is_letter(name[i]) && !is_digit(name[i]) && name[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int is_valid_attribute_name(char *name) {
    int i;
    for (i = 0; i < strlen(name); i++) {
        if (!is_letter(name[i]) && !is_digit(name[i]) && name[i] != '-' && name[i] != '_') {
            return 0;
        }
    }
    return 1;
}

int is_valid_attribute_value(char *value) {
    int i;
    if (value[0] == '"' || value[0] == '\'') {
        value++;
        for (i = 0; i < strlen(value); i++) {
            if (value[i] == '"' || value[i] == '\'') {
                return 1;
            }
        }
        return 0;
    } else {
        for (i = 0; i < strlen(value); i++) {
            if (!is_letter(value[i]) && !is_digit(value[i]) && value[i] != '-' && value[i] != '_') {
                return 0;
            }
        }
        return 1;
    }
}

struct html_tag *parse_tag(struct html_parser *parser) {
    int i;
    char *name, *attributes;

    // Skip whitespace
    while (is_whitespace(parser->input[parser->current_position])) {
        parser->current_position++;
    }

    // Read tag name
    i = parser->current_position;
    while (!is_whitespace(parser->input[parser->current_position]) && parser->input[parser->current_position] != '>' && parser->input[parser->current_position] != '/') {
        parser->current_position++;
    }
    name = strndup(parser->input + i, parser->current_position - i);
    if (!is_valid_tag_name(name)) {
        return NULL;
    }

    // Read attributes
    i = parser->current_position;
    while (parser->input[parser->current_position] != '>' && parser->input[parser->current_position] != '/') {
        parser->current_position++;
    }
    attributes = strndup(parser->input + i, parser->current_position - i);

    // Create tag
    struct html_tag *tag = create_tag(name, attributes);

    // Parse children
    while (parser->input[parser->current_position] != '>' && parser->current_position < parser->input_length) {
        parser->current_position++;
        tag->children = parse_tag(parser);
    }

    // Skip whitespace
    while (is_whitespace(parser->input[parser->current_position])) {
        parser->current_position++;
    }

    // Read closing tag
    if (parser->input[parser->current_position] != '>') {
        return NULL;
    }
    parser->current_position++;

    return tag;
}

void print_tag(struct html_tag *tag, int indent) {
    int i;

    for (i = 0; i < indent; i++) {
        printf(" ");
    }
    printf("<%s", tag->name);
    if (tag->attributes) {
        printf(" %s", tag->attributes);
    }
    printf(">\n");

    if (tag->children) {
        print_tag(tag->children, indent + 2);
    }

    for (i = 0; i < indent; i++) {
        printf(" ");
    }
    printf("</%s>\n", tag->name);
}

void print_document(struct html_document *document) {
    if (document->root) {
        print_tag(document->root, 0);
    }
}

int main() {
    char *input = "<html><head><title>My Website</title></head><body><h1>Welcome to my website!</h1><p>This is my first website.</p></body></html>";
    int input_length = strlen(input);
    struct html_parser *parser = create_parser(input, input_length);
    struct html_document *document = parser->document;
    document->root = parse_tag(parser);
    print_document(document);
    free_parser(parser);
    return 0;
}