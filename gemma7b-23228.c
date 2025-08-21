//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10

typedef struct Candidate {
    char name[20];
    int age;
    float salary;
    struct Candidate* next;
} Candidate;

Candidate* parse_resume(char* resume_text) {
    Candidate* head = NULL;
    char* line = strtok(resume_text, "\n");
    while (line) {
        char* name = strtok(line, ":");
        char* value = strtok(NULL, ":");
        if (strcmp(name, "Name") == 0) {
            strcpy(head->name, value);
        } else if (strcmp(name, "Age") == 0) {
            head->age = atoi(value);
        } else if (strcmp(name, "Salary") == 0) {
            head->salary = atof(value);
        } else {
            Candidate* new_candidate = malloc(sizeof(Candidate));
            new_candidate->next = head;
            head = new_candidate;
            strcpy(new_candidate->name, value);
            new_candidate->age = atoi(value);
            new_candidate->salary = atof(value);
        }
        line = strtok(NULL, "\n");
    }
    return head;
}

int main() {
    char* resume_text = "Name: John Doe\nAge: 25\nSalary: 50000\n\nName: Jane Doe\nAge: 30\nSalary: 60000\n";
    Candidate* head = parse_resume(resume_text);

    Candidate* current = head;
    while (current) {
        printf("Name: %s\n", current->name);
        printf("Age: %d\n", current->age);
        printf("Salary: %.2f\n", current->salary);
        printf("\n");
        current = current->next;
    }

    return 0;
}