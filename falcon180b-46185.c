//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: complete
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
    int count;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t* create_xml() {
    xml_t* xml = (xml_t*) malloc(sizeof(xml_t));
    if (xml == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    xml->count = 0;
    return xml;
}

void destroy_xml(xml_t* xml) {
    if (xml == NULL) {
        return;
    }
    free(xml);
}

int add_element(xml_t* xml, const char* name, const char* value) {
    if (xml->count >= MAX_ELEMENTS) {
        printf("Error: Too many elements\n");
        return -1;
    }
    strncpy(xml->elements[xml->count].name, name, MAX_NAME_LEN);
    strncpy(xml->elements[xml->count].value, value, MAX_VALUE_LEN);
    xml->count++;
    return 0;
}

int find_element(xml_t* xml, const char* name, char* value, int value_len) {
    int i;
    for (i = 0; i < xml->count; i++) {
        if (strcmp(xml->elements[i].name, name) == 0) {
            strncpy(value, xml->elements[i].value, value_len);
            return 0;
        }
    }
    return -1;
}

int main() {
    xml_t* xml = create_xml();
    add_element(xml, "name", "John");
    add_element(xml, "age", "30");
    char value[MAX_VALUE_LEN];
    int len;
    find_element(xml, "name", value, MAX_VALUE_LEN);
    printf("Name: %s\n", value);
    find_element(xml, "age", value, MAX_VALUE_LEN);
    printf("Age: %s\n", value);
    destroy_xml(xml);
    return 0;
}