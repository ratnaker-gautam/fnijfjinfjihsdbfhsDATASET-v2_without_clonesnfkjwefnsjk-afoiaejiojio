//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define XML_ELEMENT_MAX_NAME_SIZE 32
#define XML_ELEMENT_MAX_VALUE_SIZE 1024

typedef struct xml_element {
    char name[XML_ELEMENT_MAX_NAME_SIZE];
    char value[XML_ELEMENT_MAX_VALUE_SIZE];
    struct xml_element *next;
} xml_element_t;

typedef struct xml_parser {
    FILE *fp;
    char *buffer;
    size_t buffer_size;
    size_t buffer_index;
    xml_element_t *root_element;
} xml_parser_t;

xml_parser_t *xml_parser_create(FILE *fp)
{
    xml_parser_t *parser = malloc(sizeof(xml_parser_t));
    if (parser == NULL) {
        return NULL;
    }

    parser->fp = fp;
    parser->buffer = NULL;
    parser->buffer_size = 0;
    parser->buffer_index = 0;
    parser->root_element = NULL;

    return parser;
}

void xml_parser_destroy(xml_parser_t *parser)
{
    if (parser->buffer != NULL) {
        free(parser->buffer);
    }

    xml_element_t *element = parser->root_element;
    while (element != NULL) {
        xml_element_t *next = element->next;
        free(element);
        element = next;
    }

    free(parser);
}

int xml_parser_read_buffer(xml_parser_t *parser)
{
    if (parser->buffer == NULL) {
        parser->buffer_size = 4096;
        parser->buffer = malloc(parser->buffer_size);
        if (parser->buffer == NULL) {
            return -1;
        }
    }

    size_t bytes_read = fread(parser->buffer, 1, parser->buffer_size, parser->fp);
    if (bytes_read == 0) {
        return 0;
    }

    parser->buffer_index = 0;
    parser->buffer_size = bytes_read;

    return 1;
}

int xml_parser_get_next_char(xml_parser_t *parser)
{
    if (parser->buffer_index >= parser->buffer_size) {
        if (xml_parser_read_buffer(parser) == 0) {
            return EOF;
        }
    }

    return parser->buffer[parser->buffer_index++];
}

int xml_parser_peek_next_char(xml_parser_t *parser)
{
    if (parser->buffer_index >= parser->buffer_size) {
        if (xml_parser_read_buffer(parser) == 0) {
            return EOF;
        }
    }

    return parser->buffer[parser->buffer_index];
}

int xml_parser_get_next_word(xml_parser_t *parser, char *word, size_t word_size)
{
    int c;
    size_t word_index = 0;

    while ((c = xml_parser_get_next_char(parser)) != EOF) {
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            if (word_index > 0) {
                word[word_index] = '\0';
                return 1;
            }
            continue;
        }

        if (word_index >= word_size) {
            return -1;
        }

        word[word_index++] = c;
    }

    if (word_index > 0) {
        word[word_index] = '\0';
        return 1;
    }

    return 0;
}

int xml_parser_parse(xml_parser_t *parser)
{
    char word[XML_ELEMENT_MAX_NAME_SIZE + 1];
    xml_element_t *current_element = NULL;

    while (xml_parser_get_next_word(parser, word, sizeof(word)) == 1) {
        if (strcmp(word, "<") == 0) {
            if (xml_parser_get_next_word(parser, word, sizeof(word)) == 0) {
                return -1;
            }

            xml_element_t *new_element = malloc(sizeof(xml_element_t));
            if (new_element == NULL) {
                return -1;
            }

            strcpy(new_element->name, word);
            new_element->value[0] = '\0';
            new_element->next = NULL;

            if (parser->root_element == NULL) {
                parser->root_element = new_element;
            } else {
                current_element->next = new_element;
            }

            current_element = new_element;
        } else if (strcmp(word, ">") == 0) {
            current_element = current_element->next;
        } else {
            if (current_element == NULL) {
                return -1;
            }

            if (strlen(current_element->value) + strlen(word) + 1 > XML_ELEMENT_MAX_VALUE_SIZE) {
                return -1;
            }

            strcat(current_element->value, word);
        }
    }

    return 0;
}

int xml_parser_print_element(xml_element_t *element, int depth)
{
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    printf("<%s>", element->name);

    if (element->value[0] != '\0') {
        printf(" %s", element->value);
    }

    printf("\n");

    xml_element_t *child_element = element->next;
    while (child_element != NULL) {
        xml_parser_print_element(child_element, depth + 1);
        child_element = child_element->next;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s <xml_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 2;
    }

    xml_parser_t *parser = xml_parser_create(fp);
    if (parser == NULL) {
        perror("xml_parser_create");
        fclose(fp);
        return 3;
    }

    if (xml_parser_parse(parser) != 0) {
        printf("Error parsing XML file\n");
        xml_parser_destroy(parser);
        fclose(fp);
        return 4;
    }

    xml_parser_print_element(parser->root_element, 0);

    xml_parser_destroy(parser);
    fclose(fp);

    return 0;
}