//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 100
#define MAX_VALUE_LENGTH 200

typedef struct element {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element;

typedef struct {
    int element_count;
    element elements[MAX_ELEMENTS];
} xml_document;

void init_document(xml_document *doc) {
    doc->element_count = 0;
}

void add_element(xml_document *doc, char *name, char *value) {
    if (doc->element_count >= MAX_ELEMENTS) {
        printf("Error: maximum number of elements reached.\n");
        return;
    }

    element *elem = &doc->elements[doc->element_count];
    strcpy(elem->name, name);
    strcpy(elem->value, value);

    doc->element_count++;
}

void print_document(xml_document *doc) {
    printf("<document>\n");

    for (int i = 0; i < doc->element_count; i++) {
        element *elem = &doc->elements[i];
        printf("  <%s>%s</%s>\n", elem->name, elem->value, elem->name);
    }

    printf("</document>\n");
}

int main() {
    xml_document doc;
    init_document(&doc);

    char input[MAX_VALUE_LENGTH];
    while (fgets(input, MAX_VALUE_LENGTH, stdin)!= NULL) {
        char *name = strtok(input, " =\n");
        char *value = strtok(NULL, " =\n");

        if (name == NULL || value == NULL) {
            printf("Error: invalid input.\n");
            continue;
        }

        add_element(&doc, name, value);
    }

    print_document(&doc);

    return 0;
}