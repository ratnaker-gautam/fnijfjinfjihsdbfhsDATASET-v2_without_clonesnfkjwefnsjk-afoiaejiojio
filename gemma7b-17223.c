//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct resume_node {
    char name[MAX_NAME_LENGTH];
    struct resume_node* next;
} resume_node;

resume_node* parse_resume(char* resume_text) {
    char* name = NULL;
    resume_node* head = NULL;

    // Strip the text of all non-ASCII characters
    char* clean_text = strchr(resume_text, '\0') ? strchr(resume_text, '\0') : resume_text;

    // Iterate over the text and find the name
    for (name = strtok(clean_text, "\n"); name; name = strtok(NULL, "\n")) {
        if (strcmp(name, "Name:") == 0) {
            name = strtok(NULL, ":");
            break;
        }
    }

    // Create a new node and add it to the head
    if (name) {
        head = malloc(sizeof(resume_node));
        strcpy(head->name, name);
        head->next = NULL;
    }

    return head;
}

int main() {
    char* resume_text = "Name: John Doe\n"
                           "Address: 123 Main St.\n"
                           "Phone: (555) 123-4567\n"
                           "Email: john.doe@example.com\n";

    resume_node* head = parse_resume(resume_text);

    // Print the name of the candidate
    if (head) {
        printf("Name: %s\n", head->name);
    }

    return 0;
}