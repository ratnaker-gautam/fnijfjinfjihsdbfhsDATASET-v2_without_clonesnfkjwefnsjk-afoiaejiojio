//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

typedef struct {
    char *name;
    char *value;
} Attribute;

typedef struct {
    char *name;
    char *content;
    Attribute *attributes;
    int num_attributes;
} Element;

Element *parse_element(char *line) {
    Element *element = malloc(sizeof(Element));
    char *start_tag = strstr(line, "<");
    char *end_tag = strstr(line, ">");
    if (start_tag == NULL || end_tag == NULL) {
        return NULL;
    }
    *end_tag = '\0';
    char *name = start_tag + 1;
    element->name = malloc(strlen(name) + 1);
    strcpy(element->name, name);
    char *attributes_string = strchr(name, ' ');
    if (attributes_string != NULL) {
        *attributes_string = '\0';
        attributes_string++;
        char *attribute_string = strtok(attributes_string, " ");
        while (attribute_string != NULL) {
            char *equal_sign = strchr(attribute_string, '=');
            if (equal_sign != NULL) {
                *equal_sign = '\0';
                char *value = equal_sign + 1;
                Attribute *attribute = malloc(sizeof(Attribute));
                attribute->name = malloc(strlen(attribute_string) + 1);
                strcpy(attribute->name, attribute_string);
                attribute->value = malloc(strlen(value) + 1);
                strcpy(attribute->value, value);
                element->attributes = realloc(element->attributes, (element->num_attributes + 1) * sizeof(Attribute));
                element->attributes[element->num_attributes] = *attribute;
                element->num_attributes++;
            }
            attribute_string = strtok(NULL, " ");
        }
    }
    char *content = end_tag + 1;
    element->content = malloc(strlen(content) + 1);
    strcpy(element->content, content);
    return element;
}

void free_element(Element *element) {
    free(element->name);
    free(element->content);
    for (int i = 0; i < element->num_attributes; i++) {
        free(element->attributes[i].name);
        free(element->attributes[i].value);
    }
    free(element->attributes);
    free(element);
}

int main() {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        Element *element = parse_element(line);
        if (element != NULL) {
            printf("Element: %s\n", element->name);
            printf("Content: %s\n", element->content);
            for (int i = 0; i < element->num_attributes; i++) {
                printf("Attribute: %s = %s\n", element->attributes[i].name, element->attributes[i].value);
            }
            free_element(element);
        }
    }
    return 0;
}