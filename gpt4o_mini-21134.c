//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 128
#define MAX_ATTRS 10
#define MAX_ATTR_NAME_LENGTH 64
#define MAX_ATTR_VALUE_LENGTH 256

typedef struct {
    char name[MAX_ATTR_NAME_LENGTH];
    char value[MAX_ATTR_VALUE_LENGTH];
} Attribute;

typedef struct {
    char tag[MAX_TAG_LENGTH];
    Attribute attrs[MAX_ATTRS];
    int attr_count;
} Element;

// Function to trim whitespace
char* trim_whitespace(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';

    return str;
}

// Function to print a parsed XML element
void print_element(Element* elem) {
    printf("Tag: <%s>\n", elem->tag);
    for (int i = 0; i < elem->attr_count; i++) {
        printf("  Attribute: %s = %s\n", elem->attrs[i].name, elem->attrs[i].value);
    }
}

// Function to parse a single XML line
int parse_line(char* line, Element* elem) {
    char* start = strchr(line, '<');
    char* end = strchr(line, '>');

    if (!start || !end || end < start) {
        return 0; // Not a valid XML line
    }

    // Extract tag
    strncpy(elem->tag, start + 1, end - start - 1);
    elem->tag[end - start - 1] = '\0';

    // Extract attributes
    char* attr_start = strchr(elem->tag, ' ');
    if (attr_start) {
        *attr_start = '\0';
        attr_start++;
        char* attr_ptr = attr_start;
        elem->attr_count = 0;

        while (elem->attr_count < MAX_ATTRS && *attr_ptr) {
            Attribute* attr = &elem->attrs[elem->attr_count];
            sscanf(attr_ptr, "%63[^=]=%255[^ ]", attr->name, attr->value);
            trim_whitespace(attr->name);
            trim_whitespace(attr->value);
            elem->attr_count++;

            // Move to next attribute
            attr_ptr = strchr(attr_ptr, ' ');
            if (attr_ptr) {
                attr_ptr++;
            } else {
                break;
            }
        }
    }
    return 1; // Successfully parsed
}

// Main function to read and parse XML file
int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <xml_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* xml_file = fopen(argv[1], "r");
    if (!xml_file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    Element element;

    while (fgets(line, sizeof(line), xml_file)) {
        if (parse_line(line, &element)) {
            print_element(&element);
        } else {
            printf("Skipping invalid line: %s", line);
        }
    }

    fclose(xml_file);
    printf("Hooray! XML Parsing Complete ☺\n");
    return EXIT_SUCCESS;
}