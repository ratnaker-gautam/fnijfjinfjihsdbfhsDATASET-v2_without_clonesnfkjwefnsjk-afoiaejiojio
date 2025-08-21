//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} element_t;

typedef struct {
    int num_elements;
    element_t elements[MAX_ELEMENTS];
} xml_t;

void init_xml(xml_t *xml) {
    xml->num_elements = 0;
}

void add_element(xml_t *xml, char *name, char *value) {
    if (xml->num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        return;
    }

    strcpy(xml->elements[xml->num_elements].name, name);
    strcpy(xml->elements[xml->num_elements].value, value);
    xml->num_elements++;
}

void print_xml(xml_t *xml) {
    printf("<xml>\n");

    for (int i = 0; i < xml->num_elements; i++) {
        printf("\t<%s>%s</%s>\n", xml->elements[i].name, xml->elements[i].value, xml->elements[i].name);
    }

    printf("</xml>\n");
}

int main() {
    char buffer[MAX_VALUE_LENGTH];
    xml_t xml;
    init_xml(&xml);

    printf("Enter XML data:\n");
    while (fgets(buffer, MAX_VALUE_LENGTH, stdin)!= NULL) {
        char *name = NULL;
        char *value = NULL;
        int name_length = 0;
        int value_length = 0;

        if (strlen(buffer) > 0 && buffer[0] == '<') {
            char *start = strchr(buffer, '<');
            char *end = strchr(buffer, '>');

            if (start && end) {
                name = malloc(MAX_NAME_LENGTH);
                strncpy(name, start + 1, MAX_NAME_LENGTH - 1);
                name_length = strlen(name);

                value = malloc(MAX_VALUE_LENGTH);
                strncpy(value, end + 1, MAX_VALUE_LENGTH - 1);
                value_length = strlen(value);

                add_element(&xml, name, value);
            }
        }
    }

    print_xml(&xml);

    return 0;
}