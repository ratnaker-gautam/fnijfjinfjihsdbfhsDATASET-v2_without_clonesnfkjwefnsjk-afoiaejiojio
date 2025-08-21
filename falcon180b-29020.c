//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 200

typedef struct element {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int size;
    element_t *elements;
} xml_t;

xml_t *xml_create(void) {
    xml_t *xml = (xml_t *)malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }
    xml->size = 0;
    xml->elements = (element_t *)malloc(MAX_ELEMENTS * sizeof(element_t));
    if (xml->elements == NULL) {
        printf("Error: Memory allocation failed.\n");
        free(xml);
        return NULL;
    }
    return xml;
}

void xml_destroy(xml_t *xml) {
    free(xml->elements);
    free(xml);
}

void xml_add_element(xml_t *xml, const char *name, const char *value) {
    if (xml->size >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }
    strncpy(xml->elements[xml->size].name, name, MAX_NAME_LEN);
    strncpy(xml->elements[xml->size].value, value, MAX_VALUE_LEN);
    xml->size++;
}

void xml_print(xml_t *xml) {
    int i;
    for (i = 0; i < xml->size; i++) {
        printf("Element %d:\n", i);
        printf("  Name: %s\n", xml->elements[i].name);
        printf("  Value: %s\n", xml->elements[i].value);
    }
}

int main(int argc, char *argv[]) {
    xml_t *xml = xml_create();
    if (xml == NULL) {
        return 1;
    }
    xml_add_element(xml, "name", "John Doe");
    xml_add_element(xml, "age", "30");
    xml_add_element(xml, "city", "New York");
    xml_print(xml);
    xml_destroy(xml);
    return 0;
}