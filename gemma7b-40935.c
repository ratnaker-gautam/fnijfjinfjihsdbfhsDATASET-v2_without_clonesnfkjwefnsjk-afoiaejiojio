//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Candidate
{
    char name[MAX];
    int age;
    float salary;
    struct Candidate* next;
} Candidate;

Candidate* parse_resume(char* resume)
{
    Candidate* head = NULL;
    char* line = strtok(resume, "\n");
    while (line)
    {
        char* name = strtok(line, ":");
        char* value = strtok(NULL, ":") ;
        if (strcmp(name, "Name:") == 0)
        {
            strcpy(head->name, value);
        }
        else if (strcmp(name, "Age:") == 0)
        {
            head->age = atoi(value);
        }
        else if (strcmp(name, "Salary:") == 0)
        {
            head->salary = atof(value);
        }
        head->next = malloc(sizeof(Candidate));
        head = head->next;
        line = strtok(NULL, "\n");
    }
    return head;
}

int main()
{
    char* resume = "Name: John Doe\nAge: 25\nSalary: 50000\n";
    Candidate* head = parse_resume(resume);
    printf("Name: %s\n", head->name);
    printf("Age: %d\n", head->age);
    printf("Salary: %.2f\n", head->salary);
    return 0;
}