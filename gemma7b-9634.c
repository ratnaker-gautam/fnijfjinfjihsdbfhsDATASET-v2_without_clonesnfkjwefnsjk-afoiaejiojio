//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Candidate {
    char name[50];
    int experience;
    float salary;
} Candidate;

void parse_resume(Candidate *candidate) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        return;
    }

    // Read the resume line by line
    while (fgets(line, 100, fp) != NULL) {
        // Extract candidate's name, experience, and salary
        char *name = strstr(line, "Name:");
        char *experience = strstr(line, "Experience:");
        char *salary = strstr(line, "Salary:");

        // If the line contains candidate's name, experience, or salary, update the candidate structure
        if (name) {
            strcpy(candidate->name, name + 5);
        }
        if (experience) {
            candidate->experience = atoi(experience + 9);
        }
        if (salary) {
            candidate->salary = atof(salary + 6);
        }

        // Increment the line number
        i++;
    }

    fclose(fp);
}

int main() {
    Candidate candidate;

    parse_resume(&candidate);

    // Print candidate's name, experience, and salary
    printf("Name: %s\n", candidate.name);
    printf("Experience: %d\n", candidate.experience);
    printf("Salary: %.2f\n", candidate.salary);

    return 0;
}