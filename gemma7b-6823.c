//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

typedef struct resume_node {
    char *name;
    char *email;
    char *phone;
    struct resume_node *next;
} resume_node;

resume_node *parse_resume(char *resume_text) {
    resume_node *head = NULL;
    char *name = NULL;
    char *email = NULL;
    char *phone = NULL;

    // Tokenize the resume text
    char **tokens = NULL;
    int num_tokens = 0;
    tokens = strtok(resume_text, ";");
    num_tokens = 1;

    // Iterate over the tokens
    for (int i = 0; tokens[i] != NULL; i++) {
        // Extract the name, email, and phone from the token
        name = strstr(tokens[i], "Name:");
        email = strstr(tokens[i], "Email:");
        phone = strstr(tokens[i], "Phone:");

        // Create a new resume node
        resume_node *new_node = malloc(sizeof(resume_node));
        new_node->name = strdup(name);
        new_node->email = strdup(email);
        new_node->phone = strdup(phone);
        new_node->next = NULL;

        // Add the new node to the head of the list
        if (head == NULL) {
            head = new_node;
        } else {
            new_node->next = head;
            head = new_node;
        }
    }

    return head;
}

int main() {
    char *resume_text = "Name: John Doe\nEmail: john.doe@example.com\nPhone: (555) 123-4567\n\nName: Jane Doe\nEmail: jane.doe@example.com\nPhone: (555) 456-7890";

    resume_node *head = parse_resume(resume_text);

    // Print the resume nodes
    for (resume_node *node = head; node != NULL; node = node->next) {
        printf("Name: %s\n", node->name);
        printf("Email: %s\n", node->email);
        printf("Phone: %s\n\n", node->phone);
    }

    return 0;
}