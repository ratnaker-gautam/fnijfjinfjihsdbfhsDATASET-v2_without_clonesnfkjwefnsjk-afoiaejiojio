//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Candidate {
    char name[20];
    int age;
    float salary;
} Candidate;

Candidate parseResume(char *resume) {
    Candidate candidate;
    char *name, *age_str, *salary_str;
    int age;
    float salary;

    name = strstr(resume, "Name:");
    if (name) {
        name += 5;
        strncpy(candidate.name, name, 19);
    }

    age_str = strstr(resume, "Age:");
    if (age_str) {
        age_str += 5;
        age = atoi(age_str);
        candidate.age = age;
    }

    salary_str = strstr(resume, "Salary:");
    if (salary_str) {
        salary_str += 8;
        salary = atof(salary_str);
        candidate.salary = salary;
    }

    return candidate;
}

int main() {
    char resume[] = "John Doe\n"
                   "Age: 25\n"
                   "Salary: $50,000";

    Candidate candidate = parseResume(resume);

    printf("Name: %s\n", candidate.name);
    printf("Age: %d\n", candidate.age);
    printf("Salary: $%.2f\n", candidate.salary);

    return 0;
}