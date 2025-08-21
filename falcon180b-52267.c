//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 1000
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 200

typedef struct {
    char *name;
    char *value;
} element_t;

void parse_xml(char *xml_data) {
    char *ptr = xml_data;
    char *end_ptr = xml_data + strlen(xml_data);
    int element_count = 0;
    element_t elements[MAX_ELEMENTS];

    while (ptr < end_ptr && element_count < MAX_ELEMENTS) {
        if (*ptr == '<') {
            char *name_start = ptr + 1;
            while (ptr < end_ptr && *ptr!= '>') {
                ptr++;
            }
            char *name_end = ptr;
            *name_end = '\0';

            char *value_start = ptr + 1;
            while (ptr < end_ptr && (*ptr!= '<' || *(ptr - 1) == '\\')) {
                ptr++;
            }
            char *value_end = ptr;
            *value_end = '\0';

            int name_len = value_start - name_start;
            int value_len = value_end - value_start;

            if (name_len > 0 && name_len <= MAX_NAME_LEN &&
                value_len > 0 && value_len <= MAX_VALUE_LEN) {
                elements[element_count].name = malloc(name_len + 1);
                strncpy(elements[element_count].name, name_start, name_len);
                elements[element_count].name[name_len] = '\0';

                elements[element_count].value = malloc(value_len + 1);
                strncpy(elements[element_count].value, value_start, value_len);
                elements[element_count].value[value_len] = '\0';

                element_count++;
            }
        }
        ptr++;
    }

    printf("Number of elements: %d\n", element_count);
    for (int i = 0; i < element_count; i++) {
        printf("Name: %s, Value: %s\n", elements[i].name, elements[i].value);
    }
}

int main() {
    char xml_data[] =
        "<root>"
        "  <element name=\"name1\">value1</element>"
        "  <element name=\"name2\">value2</element>"
        "</root>";

    parse_xml(xml_data);

    return 0;
}