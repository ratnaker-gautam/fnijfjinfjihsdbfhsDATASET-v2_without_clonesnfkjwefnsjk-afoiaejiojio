//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold the parsed information
struct node {
    char* keyword;
    char* value;
    int line_number;
};

// Function to parse the input line
struct node* parse_line(char* line) {
    struct node* node = NULL;
    char* keyword = NULL;
    char* value = NULL;

    // Split the line into keyword and value
    char* token = strtok(line, " \t");
    while (token!= NULL) {
        if (strcmp(token, "keyword") == 0) {
            keyword = strtok(NULL, " \t");
        } else if (strcmp(token, "value") == 0) {
            value = strtok(NULL, " \t");
        }
        token = strtok(NULL, " \t");
    }

    // Create a new node and assign the parsed information
    node = malloc(sizeof(struct node));
    node->keyword = keyword;
    node->value = value;
    node->line_number = strtol(strtok(NULL, " \t"), NULL, 10);

    return node;
}

// Function to print the parsed information
void print_node(struct node* node) {
    printf("%s, %s, %d\n", node->keyword, node->value, node->line_number);
}

// Function to free the memory allocated for the parsed information
void free_node(struct node* node) {
    if (node!= NULL) {
        free(node->keyword);
        free(node->value);
        free(node);
    }
}

int main() {
    char* line = "keyword value 10";
    struct node* parsed_info = parse_line(line);
    printf("%s\n", parsed_info->keyword);
    printf("%s\n", parsed_info->value);
    printf("%d\n", parsed_info->line_number);
    free_node(parsed_info);

    line = "keyword value 20";
    parsed_info = parse_line(line);
    printf("%s\n", parsed_info->keyword);
    printf("%s\n", parsed_info->value);
    printf("%d\n", parsed_info->line_number);
    free_node(parsed_info);

    return 0;
}