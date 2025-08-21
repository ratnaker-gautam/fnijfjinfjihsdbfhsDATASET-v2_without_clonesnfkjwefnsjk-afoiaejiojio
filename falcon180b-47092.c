//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

xml_t *parse_xml(char *xml_str) {
    xml_t *xml = malloc(sizeof(xml_t));
    if (!xml) {
        printf("Error: could not allocate memory for xml_t\n");
        return NULL;
    }

    char *token = strtok(xml_str, "<");
    while (token!= NULL) {
        element_t *elem = malloc(sizeof(element_t));
        if (!elem) {
            printf("Error: could not allocate memory for element_t\n");
            free(xml);
            return NULL;
        }

        strncpy(elem->name, token, MAX_NAME_LEN);
        elem->name[MAX_NAME_LEN-1] = '\0';

        token = strtok(NULL, ">");
        if (token == NULL) {
            printf("Error: malformed XML\n");
            free(elem);
            free(xml);
            return NULL;
        }

        strncpy(elem->value, token, MAX_VALUE_LEN);
        elem->value[MAX_VALUE_LEN-1] = '\0';

        xml->elements[xml->num_elements++] = *elem;
        free(elem);

        token = strtok(NULL, "<");
    }

    return xml;
}

void print_xml(xml_t *xml) {
    for (int i = 0; i < xml->num_elements; i++) {
        printf("<%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }
}

int main() {
    char *xml_str = "<person><name>John</name><age>30</age></person>";
    xml_t *xml = parse_xml(xml_str);

    if (xml) {
        print_xml(xml);
        free(xml);
    }

    return 0;
}