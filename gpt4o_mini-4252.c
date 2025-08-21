//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAG_NAME 100
#define MAX_ATTR_NAME 100
#define MAX_ATTR_VALUE 256
#define MAX_CHILDREN 100

typedef struct Attribute {
    char name[MAX_ATTR_NAME];
    char value[MAX_ATTR_VALUE];
} Attribute;

typedef struct Element {
    char tag[MAX_TAG_NAME];
    Attribute attributes[MAX_CHILDREN];
    int attr_count;
    struct Element *children[MAX_CHILDREN];
    int child_count;
} Element;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

Element *create_element(const char *tag) {
    Element *element = (Element *)malloc(sizeof(Element));
    strcpy(element->tag, tag);
    element->attr_count = 0;
    element->child_count = 0;
    return element;
}

void add_attribute(Element *element, const char *name, const char *value) {
    if (element->attr_count < MAX_CHILDREN) {
        strcpy(element->attributes[element->attr_count].name, name);
        strcpy(element->attributes[element->attr_count].value, value);
        element->attr_count++;
    }
}

void add_child(Element *parent, Element *child) {
    if (parent->child_count < MAX_CHILDREN) {
        parent->children[parent->child_count++] = child;
    }
}

int is_end_tag(const char *line, int length) {
    return (line[0] == '<' && line[1] == '/' && line[length - 1] == '>');
}

int parse_line(const char *line, Element **current_element) {
    char tag[MAX_TAG_NAME];
    int is_closing_tag = 0;

    int length = strlen(line);
    if (is_end_tag(line, length)) {
        return 1; // Indicate end of current element
    }

    if (line[0] == '<' && line[length - 1] == '>') {
        sscanf(line, "<%[^ />]", tag);
        
        if (line[1] == '/') {
            is_closing_tag = 1;
        } else {
            Element *new_element = create_element(tag);
            if (*current_element) {
                add_child(*current_element, new_element);
            }
            *current_element = new_element;

            char attr_name[MAX_ATTR_NAME];
            char attr_value[MAX_ATTR_VALUE];
            char *start = strchr(line, ' ');

            if (start) {
                while (sscanf(start, " %99[^=]=%255[\"']", attr_name, attr_value) == 2) {
                    trim_whitespace(attr_name);
                    trim_whitespace(attr_value);
                    add_attribute(*current_element, attr_name, attr_value);
                    start = strchr(start, ' ');
                    if (!start) break;
                }
            }
        }
    }
    return is_closing_tag;
}

void print_element(Element *element, int depth) {
    if (!element) return;

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("<%s", element->tag);
    for (int i = 0; i < element->attr_count; i++) {
        printf(" %s=\"%s\"", element->attributes[i].name, element->attributes[i].value);
    }
    printf(">\n");

    for (int i = 0; i < element->child_count; i++) {
        print_element(element->children[i], depth + 1);
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("</%s>\n", element->tag);
}

void free_element(Element *element) {
    if (!element) return;

    for (int i = 0; i < element->child_count; i++) {
        free_element(element->children[i]);
    }
    free(element);
}

int main() {
    FILE *file = fopen("example.xml", "r");
    if (!file) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    char line[512];
    Element *root = NULL;
    Element *current_element = NULL;

    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) > 0) {
            if (parse_line(line, &current_element)) {
                current_element = current_element->children[current_element->child_count - 1];
            }
        }
    }

    fclose(file);

    print_element(root, 0);

    free_element(root);
    return EXIT_SUCCESS;
}