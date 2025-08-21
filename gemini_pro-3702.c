//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LENGTH 100
#define MAX_ATTRIBUTE_NAME_LENGTH 100
#define MAX_ATTRIBUTE_VALUE_LENGTH 100
#define MAX_NESTING_DEPTH 100

typedef enum {
    TAG_OPEN,
    TAG_CLOSE,
    TAG_SELF_CLOSE,
    ATTRIBUTE
} XML_TOKEN_TYPE;

typedef struct {
    char name[MAX_TAG_NAME_LENGTH];
    int nesting_depth;
    int num_attributes;
    struct {
        char name[MAX_ATTRIBUTE_NAME_LENGTH];
        char value[MAX_ATTRIBUTE_VALUE_LENGTH];
    } attributes[10];
} XML_TAG;

typedef struct {
    XML_TOKEN_TYPE type;
    union {
        XML_TAG tag;
        char attribute_name[MAX_ATTRIBUTE_NAME_LENGTH];
        char attribute_value[MAX_ATTRIBUTE_VALUE_LENGTH];
    };
} XML_TOKEN;

int main() {
    char *xml_string = "<root attr1=\"value1\" attr2=\"value2\"><child1 attr3=\"value3\" /><child2 /></root>";
    int xml_string_length = strlen(xml_string);

    XML_TOKEN tokens[MAX_NESTING_DEPTH];
    int num_tokens = 0;

    int i, j, k;
    int nesting_depth = 0;
    int in_tag = 0;
    int in_attribute = 0;
    char buffer[MAX_TAG_NAME_LENGTH];
    int buffer_length = 0;

    for (i = 0; i < xml_string_length; i++) {
        char c = xml_string[i];

        if (c == '<') {
            if (in_tag) {
                tokens[num_tokens].type = TAG_SELF_CLOSE;
                num_tokens++;
                nesting_depth--;
            }

            in_tag = 1;
            in_attribute = 0;
            buffer_length = 0;
        } else if (c == '>') {
            in_tag = 0;

            if (buffer_length > 0) {
                tokens[num_tokens].type = TAG_OPEN;
                strcpy(tokens[num_tokens].tag.name, buffer);
                tokens[num_tokens].tag.nesting_depth = nesting_depth;
                num_tokens++;
                nesting_depth++;
            }
        } else if (c == '/') {
            in_tag = 0;

            if (buffer_length > 0) {
                tokens[num_tokens].type = TAG_CLOSE;
                strcpy(tokens[num_tokens].tag.name, buffer);
                tokens[num_tokens].tag.nesting_depth = nesting_depth;
                num_tokens++;
                nesting_depth--;
            }
        } else if (c == ' ' && in_tag) {
            if (buffer_length > 0) {
                tokens[num_tokens].type = ATTRIBUTE;
                strcpy(tokens[num_tokens].attribute_name, buffer);
                num_tokens++;
                in_attribute = 1;
                buffer_length = 0;
            }
        } else if (c == '=' && in_attribute) {
            in_attribute = 0;
        } else if (in_attribute) {
            buffer[buffer_length++] = c;
        } else if (in_tag) {
            buffer[buffer_length++] = c;
        }
    }

    printf("XML Tokens:\n");
    for (i = 0; i < num_tokens; i++) {
        switch (tokens[i].type) {
            case TAG_OPEN:
                printf("TAG_OPEN: %s (%d)\n", tokens[i].tag.name, tokens[i].tag.nesting_depth);
                break;
            case TAG_CLOSE:
                printf("TAG_CLOSE: %s (%d)\n", tokens[i].tag.name, tokens[i].tag.nesting_depth);
                break;
            case TAG_SELF_CLOSE:
                printf("TAG_SELF_CLOSE: %s (%d)\n", tokens[i].tag.name, tokens[i].tag.nesting_depth);
                break;
            case ATTRIBUTE:
                printf("ATTRIBUTE: %s = %s\n", tokens[i].attribute_name, tokens[i].attribute_value);
                break;
        }
    }

    return 0;
}