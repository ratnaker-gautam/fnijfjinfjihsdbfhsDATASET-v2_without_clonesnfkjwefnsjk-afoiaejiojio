//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for linked list
struct Node {
    char *data;
    struct Node *next;
};

// Function to create a new node with given data
struct Node* createNode(char *data) {
    struct Node *node = (struct Node*) malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to add a skill to the linked list
void addSkill(struct Node** head, char *skill) {
    struct Node *node = createNode(skill);
    node->next = *head;
    *head = node;
}

// Function to print the linked list
void printList(struct Node *node) {
    while (node!= NULL) {
        printf("%s -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

// Function to free memory used by the linked list
void freeList(struct Node *node) {
    while (node!= NULL) {
        free(node->data);
        struct Node *temp = node;
        node = node->next;
        free(temp);
    }
}

// Function to parse the resume and extract skills
void parseResume(char *resume, struct Node** head) {
    char *token = strtok(resume, " ");
    while (token!= NULL) {
        if (strstr(token, "skill")) {
            token = strtok(NULL, " ");
            while (token!= NULL && strcmp(token, ":")!= 0) {
                addSkill(head, token);
                token = strtok(NULL, " ");
            }
        }
        token = strtok(NULL, " ");
    }
}

// Main function
int main() {
    char resume[] = "Name: John Doe\n"
                    "Address: 123 Main St.\n"
                    "Phone: 555-1234\n"
                    "Email: johndoe@example.com\n"
                    "Objective: To obtain a challenging position in a dynamic organization.\n"
                    "Education:\n"
                    " - Bachelor's degree in Computer Science from XYZ University.\n"
                    "Skills:\n"
                    " - Programming in C, C++, Java, and Python.\n"
                    " - Web development using HTML, CSS, and JavaScript.\n"
                    " - Database management with MySQL and MongoDB.\n"
                    "Experience:\n"
                    " - Intern at ABC Corporation, where I developed a web application using React.\n"
                    " - Volunteer at DEF Nonprofit, where I taught basic computer skills to seniors.\n";
    struct Node *head = NULL;
    parseResume(resume, &head);
    printList(head);
    freeList(head);
    return 0;
}