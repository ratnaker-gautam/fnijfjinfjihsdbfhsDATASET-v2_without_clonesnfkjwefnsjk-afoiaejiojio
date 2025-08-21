//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ELEMENTS 100
#define MAX_TAG_LENGTH 64

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_LINE_LENGTH];
} XmlElement;

void parse_line(const char *line, XmlElement *element) {
    char *start_tag = strchr(line, '<');
    char *end_tag = strchr(line, '>');

    if (start_tag && end_tag && start_tag < end_tag) {
        size_t tag_length = end_tag - start_tag - 1;
        strncpy(element->tag, start_tag + 1, tag_length);
        element->tag[tag_length] = '\0'; // Null-terminate the tag string

        char *value_start = end_tag + 1;
        char *value_end = strchr(value_start, '<');
        if (value_end) {
            size_t value_length = value_end - value_start;
            strncpy(element->value, value_start, value_length);
            element->value[value_length] = '\0'; // Null-terminate the value string
        }
    }
}

void print_xml_elements(XmlElement *elements, int count) {
    for (int i = 0; i < count; i++) {
        printf("Tag: %s\nValue: %s\n", elements[i].tag, elements[i].value);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <xml-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    XmlElement elements[MAX_ELEMENTS];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < MAX_ELEMENTS) {
        // Parse each line for XML elements
        parse_line(line, &elements[count]);
        count++;
    }

    fclose(file);
    print_xml_elements(elements, count);

    return EXIT_SUCCESS;
}