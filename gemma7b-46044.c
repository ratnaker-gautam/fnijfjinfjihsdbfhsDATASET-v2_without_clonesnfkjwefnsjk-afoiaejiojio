//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct Candidate {
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
} Candidate;

Candidate parse_resume(char *resume_text) {
    Candidate candidate;
    char *name_start, *name_end, *age_start, *age_end, *salary_start, *salary_end;

    // Extract candidate's name
    name_start = strstr(resume_text, "Name:");
    if (name_start) {
        name_start += 5;
        name_end = strchr(name_start, ',');
        strncpy(candidate.name, name_start, name_end - name_start);
    }

    // Extract candidate's age
    age_start = strstr(resume_text, "Age:");
    if (age_start) {
        age_start += 5;
        age_end = strstr(age_start, " ");
        candidate.age = atoi(age_start);
    }

    // Extract candidate's salary
    salary_start = strstr(resume_text, "Salary:");
    if (salary_start) {
        salary_start += 8;
        salary_end = strstr(salary_start, "$");
        candidate.salary = atof(salary_start);
    }

    return candidate;
}

int main() {
    char resume_text[] = "Name: John Doe\nAge: 25\nSalary: $50,000";

    Candidate candidate = parse_resume(resume_text);

    printf("Name: %s\n", candidate.name);
    printf("Age: %d\n", candidate.age);
    printf("Salary: $%f\n", candidate.salary);

    return 0;
}