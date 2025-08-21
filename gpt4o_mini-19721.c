//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME 256
#define MAX_ATTR_NAME 256
#define MAX_ATTR_VALUE 256

typedef struct {
    char name[MAX_TAG_NAME];
    char attrs[MAX_ATTR_NAME][MAX_ATTR_VALUE];
    char attr_values[MAX_ATTR_NAME][MAX_ATTR_VALUE];
    int attr_count;
} Element;

void parse_element(const char *line, Element *elem) {
    char *p = strchr(line, '<');
    if (!p) return;

    p++; // skip '<'
    char *end = strchr(p, '>');
    if (!end) return;

    // Get the tag name
    char *space = strchr(p, ' ');
    if (space && space < end) {
        strncpy(elem->name, p, space - p);
        elem->name[space - p] = '\0';

        // Parse attributes
        char *attr_ptr = space;
        while (attr_ptr < end) {
            char attr_name[MAX_ATTR_NAME] = {0};
            char attr_value[MAX_ATTR_VALUE] = {0};

            sscanf(attr_ptr, "%s=%s", attr_name, attr_value);
            attr_value[strlen(attr_value) - 1] = '\0'; // remove trailing quote

            strcpy(elem->attrs[elem->attr_count], attr_name);
            strcpy(elem->attr_values[elem->attr_count], attr_value);
            elem->attr_count++;
            
            attr_ptr = strchr(attr_ptr, ' ');
            if (attr_ptr) attr_ptr++; // move past the space
        }
    } else {
        strncpy(elem->name, p, end - p);
        elem->name[end - p] = '\0';
    }
}

void print_element(const Element *elem) {
    printf("Element: %s\n", elem->name);
    for (int i = 0; i < elem->attr_count; i++) {
        printf("  %s: %s\n", elem->attrs[i], elem->attr_values[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        Element elem = {0};
        parse_element(line, &elem);
        if (strlen(elem.name) > 0) {
            print_element(&elem);
        }
    }

    fclose(file);
    return EXIT_SUCCESS;
}