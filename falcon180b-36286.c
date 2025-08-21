//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *value;
} attribute_t;

typedef struct {
    char *tag;
    int num_attributes;
    attribute_t *attributes;
} element_t;

void print_element(element_t *element) {
    printf("<%s", element->tag);
    for (int i = 0; i < element->num_attributes; i++) {
        printf(" %s=\"%s\"", element->attributes[i].name, element->attributes[i].value);
    }
    printf(">");
}

void print_attributes(attribute_t *attributes, int num_attributes) {
    for (int i = 0; i < num_attributes; i++) {
        printf("%s=\"%s\" ", attributes[i].name, attributes[i].value);
    }
}

int main() {
    element_t *root = malloc(sizeof(element_t));
    root->tag = "html";
    root->num_attributes = 0;
    root->attributes = NULL;

    element_t *head = malloc(sizeof(element_t));
    head->tag = "head";
    head->num_attributes = 0;
    head->attributes = NULL;

    element_t *title = malloc(sizeof(element_t));
    title->tag = "title";
    title->num_attributes = 0;
    title->attributes = NULL;

    element_t *body = malloc(sizeof(element_t));
    body->tag = "body";
    body->num_attributes = 0;
    body->attributes = NULL;

    attribute_t *title_text = malloc(sizeof(attribute_t));
    title_text->name = "text";
    title_text->value = "My Medieval HTML Page";

    attribute_t *body_bgcolor = malloc(sizeof(attribute_t));
    body_bgcolor->name = "bgcolor";
    body_bgcolor->value = "#F5DEB3";

    attribute_t *body_text = malloc(sizeof(attribute_t));
    body_text->name = "text";
    body_text->value = "#000000";

    root->attributes = malloc(sizeof(attribute_t) * 1);
    root->attributes[0] = *title_text;
    root->num_attributes = 1;

    head->attributes = malloc(sizeof(attribute_t) * 1);
    head->attributes[0] = *title_text;
    head->num_attributes = 1;

    title->attributes = malloc(sizeof(attribute_t) * 1);
    title->attributes[0] = *title_text;
    title->num_attributes = 1;

    body->attributes = malloc(sizeof(attribute_t) * 3);
    body->attributes[0] = *body_bgcolor;
    body->attributes[1] = *body_text;
    body->attributes[2] = *title_text;
    body->num_attributes = 3;

    printf("<!DOCTYPE html>\n");
    print_element(root);
    print_element(head);
    print_element(title);
    print_attributes(body->attributes, body->num_attributes);
    printf("</head>\n");
    printf("<body>\n");
    print_attributes(body->attributes, body->num_attributes);
    printf("</body>\n");
    printf("</html>\n");

    return 0;
}