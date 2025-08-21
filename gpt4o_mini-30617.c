//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_XML_SIZE 1024

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
} XmlElement;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while(isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;

    // Null-terminate the trimmed string
    *(end + 1) = '\0';
}

int parse_xml(const char *xml, XmlElement *elements, int max_elements) {
    const char *cursor = xml;
    int element_count = 0;

    while (*cursor && element_count < max_elements) {
        // Find the start of a tag
        const char *start_tag = strchr(cursor, '<');
        if (!start_tag) break;

        // Find the end of the tag
        const char *end_tag = strchr(start_tag, '>');
        if (!end_tag) break;

        // Extract the tag name
        size_t tag_length = end_tag - start_tag - 1;
        if (tag_length > 0 && tag_length < MAX_TAG_LENGTH) {
            strncpy(elements[element_count].tag, start_tag + 1, tag_length);
            elements[element_count].tag[tag_length] = '\0';
            trim_whitespace(elements[element_count].tag);
        } else {
            break;
        }

        // Move cursor past the end of the tag
        cursor = end_tag + 1;

        // Find the value
        const char *value_start = cursor;
        const char *value_end = strchr(value_start, '<');
        if (!value_end) break;

        // Extract the value
        size_t value_length = value_end - value_start;
        if (value_length > 0 && value_length < MAX_VALUE_LENGTH) {
            strncpy(elements[element_count].value, value_start, value_length);
            elements[element_count].value[value_length] = '\0';
            trim_whitespace(elements[element_count].value);
        } else {
            break;
        }

        // Move cursor past the end of the value
        cursor = value_end;

        // Increment element count
        element_count++;
    }
    return element_count;
}

void print_parsed_elements(XmlElement *elements, int count) {
    printf("Parsed XML Elements:\n");
    for (int i = 0; i < count; i++) {
        printf("Tag: <%s>, Value: \"%s\"\n", elements[i].tag, elements[i].value);
    }
}

int main() {
    char xml_data[MAX_XML_SIZE] = "<name>John Doe</name><age>30</age><city>New York</city>";
    
    XmlElement elements[MAX_XML_SIZE];
    int element_count = parse_xml(xml_data, elements, MAX_XML_SIZE);

    if (element_count > 0) {
        print_parsed_elements(elements, element_count);
    } else {
        printf("No valid XML elements found!\n");
    }

    return 0;
}