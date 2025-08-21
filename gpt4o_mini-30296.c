//GPT-4o-mini DATASET v1.0 Category: Building a XML Parser ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct Element {
    char *tag;
    char *content;
    struct Element *next;
} Element;

Element *create_element(const char *tag, const char *content) {
    Element *new_element = malloc(sizeof(Element));
    new_element->tag = strdup(tag);
    new_element->content = strdup(content);
    new_element->next = NULL;
    return new_element;
}

void free_element(Element *element) {
    if (element) {
        free(element->tag);
        free(element->content);
        free(element);
    }
}

void parse_line(const char *line, Element **head) {
    char *start_tag = strstr(line, "<");
    char *end_tag = strstr(line, ">");
    char *closing_tag = strstr(line, "</");

    if (start_tag && end_tag && !closing_tag) {
        // Extracting the tag
        size_t tag_length = end_tag - start_tag - 1;
        char *tag = strndup(start_tag + 1, tag_length);
        
        // Extracting content
        char *content_start = end_tag + 1;
        char *content_end = strstr(content_start, start_tag);
        
        if (content_end) {
            size_t content_length = content_end - content_start;
            char *content = strndup(content_start, content_length);

            // Create the element and add to the list
            Element *new_element = create_element(tag, content);
            new_element->next = *head;
            *head = new_element;

            // Clean up
            free(tag);
            free(content);
        }
    }
}

void print_elements(Element *head) {
    Element *current = head;
    while (current) {
        printf("Tag: %s\nContent: %s\n\n", current->tag, current->content);
        current = current->next;
    }
}

void free_elements(Element *head) {
    while (head) {
        Element *temp = head;
        head = head->next;
        free_element(temp);
    }
}

void parse_xml_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    Element *head = NULL;

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &head);
    }

    fclose(file);
    print_elements(head);
    free_elements(head);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <xml_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    parse_xml_file(argv[1]);
    
    return EXIT_SUCCESS;
}