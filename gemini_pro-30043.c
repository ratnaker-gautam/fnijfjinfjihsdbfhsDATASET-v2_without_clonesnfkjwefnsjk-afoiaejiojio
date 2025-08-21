//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct html_element {
    char *name;
    char **attrs;
    int num_attrs;
    char *content;
};

struct html_document {
    struct html_element *root;
};

struct html_parser {
    char *input;
    int pos;
    int len;
};

void html_parser_init(struct html_parser *parser, char *input) {
    parser->input = input;
    parser->pos = 0;
    parser->len = strlen(input);
}

int html_parser_next(struct html_parser *parser) {
    if (parser->pos >= parser->len) {
        return 0;
    }
    return parser->input[parser->pos++];
}

void html_parser_skip_whitespace(struct html_parser *parser) {
    while (html_parser_next(parser) == ' ' || html_parser_next(parser) == '\n' || html_parser_next(parser) == '\r' || html_parser_next(parser) == '\t') {
    }
}

char *html_parser_read_tag_name(struct html_parser *parser) {
    char *name = malloc(1);
    int name_len = 0;
    while (html_parser_next(parser) != ' ' && html_parser_next(parser) != '>' && html_parser_next(parser) != '\n' && html_parser_next(parser) != '\r' && html_parser_next(parser) != '\t') {
        name = realloc(name, name_len + 1);
        name[name_len++] = parser->input[parser->pos - 1];
    }
    name[name_len] = '\0';
    return name;
}

char **html_parser_read_attrs(struct html_parser *parser) {
    char **attrs = malloc(1);
    int num_attrs = 0;
    while (html_parser_next(parser) != '>' && html_parser_next(parser) != '\n' && html_parser_next(parser) != '\r' && html_parser_next(parser) != '\t') {
        char *attr = malloc(1);
        int attr_len = 0;
        while (html_parser_next(parser) != '=' && html_parser_next(parser) != ' ' && html_parser_next(parser) != '>' && html_parser_next(parser) != '\n' && html_parser_next(parser) != '\r' && html_parser_next(parser) != '\t') {
            attr = realloc(attr, attr_len + 1);
            attr[attr_len++] = parser->input[parser->pos - 1];
        }
        attr[attr_len] = '\0';
        attrs = realloc(attrs, (num_attrs + 1) * sizeof(char *));
        attrs[num_attrs++] = attr;
    }
    return attrs;
}

char *html_parser_read_content(struct html_parser *parser) {
    char *content = malloc(1);
    int content_len = 0;
    while (html_parser_next(parser) != '<' && html_parser_next(parser) != '\n' && html_parser_next(parser) != '\r' && html_parser_next(parser) != '\t') {
        content = realloc(content, content_len + 1);
        content[content_len++] = parser->input[parser->pos - 1];
    }
    content[content_len] = '\0';
    return content;
}

struct html_element *html_parser_parse(struct html_parser *parser) {
    struct html_element *element = malloc(sizeof(struct html_element));
    html_parser_skip_whitespace(parser);
    if (html_parser_next(parser) != '<') {
        return NULL;
    }
    element->name = html_parser_read_tag_name(parser);
    element->attrs = html_parser_read_attrs(parser);
    element->num_attrs = 0;
    while (element->attrs[element->num_attrs] != NULL) {
        element->num_attrs++;
    }
    element->content = html_parser_read_content(parser);
    return element;
}

void html_element_free(struct html_element *element) {
    free(element->name);
    for (int i = 0; i < element->num_attrs; i++) {
        free(element->attrs[i]);
    }
    free(element->attrs);
    free(element->content);
    free(element);
}

void html_document_free(struct html_document *document) {
    html_element_free(document->root);
    free(document);
}

int main() {
    char *html = "<html><body><h1>Hello, world!</h1></body></html>";
    struct html_parser parser;
    html_parser_init(&parser, html);
    struct html_element *root = html_parser_parse(&parser);
    printf("%s\n", root->content);
    html_element_free(root);
    return 0;
}