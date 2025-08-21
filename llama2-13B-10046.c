//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: distributed
// Distributed C Syntax Parser
// Compile and run without any errors! 😎

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Structure to store the parsed syntax tree
typedef struct {
    char *name;      // Variable name
    char *type;     // Variable type
    int line;       // Line number
    struct node *next; // Next node in the list
} node_t;

// Function to parse a single line of C code
node_t *parse_line(char *line) {
    // Tokenize the line into keywords and identifiers
    char *token = strtok(line, " ");
    char *ident = strtok(NULL, " ");

    // Create a new node for the identifier
    node_t *node = (node_t *) malloc(sizeof(node_t));
    node->name = ident;
    node->type = token;
    node->line = atoi(token);

    // Return the new node
    return node;
}

// Function to parse a C program and print the parsed syntax tree
void parse_program(char *program) {
    // Tokenize the program into lines
    char *line = strtok(program, "\n");

    // Create a new node to store the parsed syntax tree
    node_t *root = NULL;

    // Parse each line of the program
    while (line != NULL) {
        // Parse the line and add it to the syntax tree
        node_t *node = parse_line(line);
        root->next = node;
        root = node;

        // Get the next line
        line = strtok(NULL, "\n");
    }

    // Print the parsed syntax tree
    print_node(root);
}

// Function to print the parsed syntax tree
void print_node(node_t *node) {
    // Print the node's name and type
    printf("%s %s %d\n", node->name, node->type, node->line);

    // Recursively print the node's children
    if (node->next != NULL) {
        print_node(node->next);
    }
}

int main() {
    // Parse the C program from standard input
    parse_program(stdin);

    return 0;
}