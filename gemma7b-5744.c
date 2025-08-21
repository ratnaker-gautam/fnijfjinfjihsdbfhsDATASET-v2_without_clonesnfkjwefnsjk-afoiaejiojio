//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct Candidate
{
    char name[MAX];
    int age;
    float salary;
    struct Candidate* next;
} Candidate;

void parse_resume(char* resume)
{
    Candidate* head = NULL;
    Candidate* tail = NULL;

    char* line = strtok(resume, "\n");
    while (line)
    {
        char* name = strtok(line, ":");
        char* value = strtok(NULL, ":");

        Candidate* new_candidate = (Candidate*)malloc(sizeof(Candidate));
        strcpy(new_candidate->name, name);
        new_candidate->age = atoi(value);
        new_candidate->salary = atof(value);

        if (head == NULL)
        {
            head = new_candidate;
            tail = new_candidate;
        }
        else
        {
            tail->next = new_candidate;
            tail = new_candidate;
        }
        line = strtok(NULL, "\n");
    }

    // Print candidates
    Candidate* current = head;
    while (current)
    {
        printf("%s, %d, %.2f\n", current->name, current->age, current->salary);
        current = current->next;
    }
}

int main()
{
    char resume[] = "John Doe: 25, 50000\nJane Doe: 30, 60000\nPeter Pan: 16, 30000";

    parse_resume(resume);

    return 0;
}