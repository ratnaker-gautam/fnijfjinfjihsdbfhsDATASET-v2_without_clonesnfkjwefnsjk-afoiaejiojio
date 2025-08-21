//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512
#define MAX_TAG_LENGTH 64
#define MAX_ATTR_LENGTH 128

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char attrs[MAX_ATTR_LENGTH];
} Tag;

typedef struct {
    char content[MAX_LINE_LENGTH];
} Line;

typedef struct {
    Tag tag;
    Line content;
} Element;

void add_tag(Element *elem, char *tag, char *attrs) {
    strcpy(elem->tag.tag, tag);
    strcpy(elem->tag.attrs, attrs);
}

void add_content(Element *elem, char *content) {
    strcpy(elem->content.content, content);
}

void print_element(Element *elem) {
    printf("<%s>", elem->tag.tag);
    if (strcmp(elem->tag.attrs, "")) {
        printf(" %s", elem->tag.attrs);
    }
    printf("</%s>", elem->tag.tag);
    printf("%s", elem->content.content);
}

void print_html(Element *root) {
    print_element(root);
}

int main() {
    Element root;

    add_tag(&root, "html", "");
    add_content(&root, "<!DOCTYPE html>\n");

    add_tag(&root, "head", "");
    add_content(&root, "<meta charset=\"UTF-8\">\n");

    add_tag(&root, "title", "");
    add_content(&root, "Example HTML Page");

    add_tag(&root, "body", "");
    add_content(&root, "<h1>Hello, world!</h1>");

    print_html(&root);

    return 0;
}