//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for XML tags
typedef struct tag_t {
    char *name;
    char *value;
} tag_t;

// Define a structure for XML document
typedef struct document_t {
    char *name;
    tag_t *tags;
    int tag_count;
} document_t;

// Function to parse XML document
document_t *parse_xml(char *xml) {
    document_t *doc = malloc(sizeof(document_t));

    // Split the XML into tags
    char *tag = strtok(xml, " \t\n");
    while (tag!= NULL) {
        tag_t *tag_info = malloc(sizeof(tag_t));
        tag_info->name = strtok(NULL, " \t\n");
        tag_info->value = strtok(NULL, " \t\n");

        doc->tags = realloc(doc->tags, (doc->tag_count + 1) * sizeof(tag_t));
        doc->tags[doc->tag_count] = *tag_info;
        doc->tag_count++;

        tag = strtok(NULL, " \t\n");
    }

    // Set the document name
    doc->name = strtok(xml, " \t\n");

    return doc;
}

// Function to print XML document
void print_xml(document_t *doc) {
    printf("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    printf("<%s>\n", doc->name);
    for (int i = 0; i < doc->tag_count; i++) {
        printf("  <%s>%s</%s>\n", doc->tags[i].name, doc->tags[i].value, doc->tags[i].name);
    }
    printf("</%s>\n", doc->name);
}

int main() {
    char xml[] = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                 "<doc>\n"
                 "  <title>Sample XML</title>\n"
                 "  <author>John Doe</author>\n"
                 "</doc>\n";

    document_t *doc = parse_xml(xml);
    print_xml(doc);
    free(doc);

    return 0;
}