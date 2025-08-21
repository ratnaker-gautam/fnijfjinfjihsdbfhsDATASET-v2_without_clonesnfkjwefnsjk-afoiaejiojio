//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_NAME_LEN 256
#define MAX_CONTENT_LEN 512
#define MAX_XML_SIZE 4096

typedef struct {
    char tag[MAX_TAG_NAME_LEN];
    char content[MAX_CONTENT_LEN];
} XmlElement;

void trim_newline(char *str) {
    str[strcspn(str, "\n")] = 0; // Remove newline character
}

int parse_xml(FILE *file, XmlElement *elements, int max_elements) {
    char buffer[MAX_XML_SIZE];
    int count = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        char *start_tag = strchr(buffer, '<');
        char *end_tag = strchr(buffer, '>');

        if (start_tag && end_tag && count < max_elements) {
            // Extract tag name
            size_t tag_length = end_tag - start_tag - 1;
            if (tag_length < MAX_TAG_NAME_LEN) {
                strncpy(elements[count].tag, start_tag + 1, tag_length);
                elements[count].tag[tag_length] = '\0'; // Null-terminate
            }

            // Extract content
            char *content_start = end_tag + 1;
            char *content_end = strchr(content_start, '<');
            if (content_end) {
                size_t content_length = content_end - content_start;
                if (content_length < MAX_CONTENT_LEN) {
                    strncpy(elements[count].content, content_start, content_length);
                    elements[count].content[content_length] = '\0'; // Null-terminate
                }
                trim_newline(elements[count].content); // Remove newline if present
                count++;
            }
        }
    }
    return count;
}

void print_elements(XmlElement *elements, int count) {
    printf("Parsed XML Elements:\n");
    for (int i = 0; i < count; i++) {
        printf("Tag: %s\n", elements[i].tag);
        printf("Content: %s\n", elements[i].content);
        printf("------------------------\n");
    }
}

int main() {
    const char *filename = "sample.xml"; // Input your XML file name here
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    XmlElement elements[MAX_XML_SIZE];
    int element_count = parse_xml(file, elements, MAX_XML_SIZE);
    fclose(file);

    if (element_count > 0) {
        print_elements(elements, element_count);
    } else {
        printf("No valid XML elements found!\n");
    }

    return EXIT_SUCCESS;
}