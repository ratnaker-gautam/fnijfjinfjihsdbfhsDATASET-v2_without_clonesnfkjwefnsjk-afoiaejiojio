//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAGS 100
#define MAX_ATTRIBS 10

typedef struct {
    char *name;
    char *value;
} Attribute;

typedef struct {
    char *name;
    int num_attribs;
    Attribute attribs[MAX_ATTRIBS];
} Tag;

typedef struct {
    int num_tags;
    Tag tags[MAX_TAGS];
} XMLDoc;

XMLDoc* parse_xml(char *xml) {
    XMLDoc *doc = malloc(sizeof(XMLDoc));
    char *start, *end;

    // Parse tags
    start = xml;
    while ((start = strstr(start, "<")) != NULL) {
        if ((end = strstr(start, ">")) == NULL) {
            break;
        }

        char *name = malloc(end - start);
        strncpy(name, start + 1, end - start - 1);
        name[end - start - 1] = '\0';

        Tag tag = {name, 0};
        doc->tags[doc->num_tags++] = tag;

        // Parse attributes
        start = end + 1;
        while ((start = strstr(start, " ")) != NULL) {
            if ((end = strstr(start, "=")) == NULL || (start = strstr(end, "\"")) == NULL) {
                break;
            }

            char *attr_name = malloc(end - start);
            strncpy(attr_name, start + 1, end - start - 1);
            attr_name[end - start - 1] = '\0';

            start = end + 1;
            if ((end = strstr(start, "\"")) == NULL) {
                break;
            }

            char *attr_value = malloc(end - start);
            strncpy(attr_value, start, end - start);
            attr_value[end - start] = '\0';

            Attribute attrib = {attr_name, attr_value};
            tag.attribs[tag.num_attribs++] = attrib;
        }

        start = end + 1;
    }

    return doc;
}

void print_xml(XMLDoc *doc) {
    for (int i = 0; i < doc->num_tags; i++) {
        Tag tag = doc->tags[i];

        printf("<%s", tag.name);

        for (int j = 0; j < tag.num_attribs; j++) {
            Attribute attrib = tag.attribs[j];
            printf(" %s=\"%s\"", attrib.name, attrib.value);
        }

        printf(">\n");
    }
}

int main() {
    char *xml = "<root><child1 attr1=\"value1\" attr2=\"value2\"/><child2/></root>";

    XMLDoc *doc = parse_xml(xml);
    print_xml(doc);

    return 0;
}