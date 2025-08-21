//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Parse a line of HTML into a linked list of tags
struct tag_node {
    char *name;
    char *content;
    struct tag_node *next;
};

struct tag_node *parse_line(char *line) {
    struct tag_node *head = NULL;
    struct tag_node *tail = NULL;

    char *tag_name = strtok(line, "<>");

    while (tag_name != NULL) {
        struct tag_node *new_node = malloc(sizeof(struct tag_node));
        
        new_node->name = strdup(tag_name);
        
        if (line[0] == '<') {
            // Opening tag
            new_node->content = NULL;
        } 
        else {
            // Closing tag
            char *content = strtok(NULL, "<>");
            
            new_node->content = strdup(content);
        }
        
        new_node->next = NULL;
        
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } 
        else {
            tail->next = new_node;
            tail = new_node;
        }

        tag_name = strtok(NULL, "<>");
    }

    return head;
}

// Pretty-print a linked list of tags
void print_tags(struct tag_node *head) {
    while (head != NULL) {
        if (head->content == NULL) {
            printf("<%s>\n", head->name);
        } 
        else {
            printf("</%s>\n", head->name);
        }

        head = head->next;
    }
}

// Free a linked list of tags
void free_tags(struct tag_node *head) {
    while (head != NULL) {
        struct tag_node *next = head->next;
        
        free(head->name);
        
        if (head->content != NULL) {
            free(head->content);
        }
        
        free(head);
        
        head = next;
    }
}

int main() {
    // Read the HTML from a file
    FILE *fp = fopen("input.html", "r");
    
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Parse the line into a linked list of tags
        struct tag_node *tags = parse_line(line);

        // Pretty-print the linked list of tags
        print_tags(tags);

        // Free the linked list of tags
        free_tags(tags);
    }

    // Close the file
    fclose(fp);

    return 0;
}