//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} document_t;

void init_document(document_t *doc) {
    doc->num_elements = 0;
}

void add_element(document_t *doc, const char *name, const char *value) {
    if (doc->num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    strcpy(doc->elements[doc->num_elements].name, name);
    strcpy(doc->elements[doc->num_elements].value, value);

    doc->num_elements++;
}

void print_document(const document_t *doc) {
    printf("<document>\n");

    for (int i = 0; i < doc->num_elements; i++) {
        printf("\t<%s>%s</%s>\n", doc->elements[i].name, doc->elements[i].value, doc->elements[i].name);
    }

    printf("</document>\n");
}

int main() {
    document_t doc;
    init_document(&doc);

    add_element(&doc, "name", "John Doe");
    add_element(&doc, "age", "30");
    add_element(&doc, "city", "New York");

    print_document(&doc);

    return 0;
}