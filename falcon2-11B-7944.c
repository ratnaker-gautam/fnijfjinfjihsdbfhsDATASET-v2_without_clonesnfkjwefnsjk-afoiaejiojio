//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define XML_BUFFER_SIZE 1024

typedef struct {
    char *tag;
    char *content;
} xml_element_t;

int parse_xml_file(const char *filename, xml_element_t *elements) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Failed to open file");
        return -1;
    }

    char buffer[XML_BUFFER_SIZE];
    int line_number = 1;
    int col_number = 1;
    int depth = 0;
    int i = 0;

    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        if (buffer[0] == '<') {
            depth++;
        } else if (buffer[0] == '>') {
            depth--;
        }

        if (buffer[0] == '<' && buffer[1] == '/' && depth == 0) {
            // end of element tag
            if (elements[i].tag!= NULL) {
                printf("Element '%s' - '%s'\n", elements[i].tag, elements[i].content);
            }
            elements[i].tag = NULL;
            elements[i].content = NULL;
        } else if (buffer[0] == '<' && depth > 0) {
            // start of element tag
            char *tag = strstr(buffer, " ");
            if (tag!= NULL) {
                tag += 1;
                tag[strlen(tag) - 1] = '\0';
                elements[i].tag = strdup(tag);
            }
        } else if (buffer[0] == '<' && depth == 0) {
            // start of attribute tag
            char *tag = strstr(buffer, " ");
            if (tag!= NULL) {
                tag += 1;
                tag[strlen(tag) - 1] = '\0';
                elements[i].tag = strdup(tag);
            }
        } else if (buffer[0] == '>' && depth > 0) {
            // end of element content
            if (elements[i].tag!= NULL) {
                elements[i].content = strdup(buffer);
            }
        } else if (buffer[0] == '>' && depth == 0) {
            // end of attribute tag
            if (elements[i].tag!= NULL) {
                printf("Attribute '%s' - '%s'\n", elements[i].tag, elements[i].content);
                elements[i].tag = NULL;
                elements[i].content = NULL;
            }
        } else {
            if (elements[i].tag!= NULL) {
                if (line_number > 1) {
                    printf("Attribute '%s' - '%s'\n", elements[i].tag, elements[i].content);
                    elements[i].tag = NULL;
                    elements[i].content = NULL;
                }
            }
        }

        i++;
    }

    fclose(fp);
    return 0;
}

int main() {
    xml_element_t elements[100];

    int i = 0;
    while (parse_xml_file("example.xml", elements + i) == 0) {
        i++;
    }

    return 0;
}