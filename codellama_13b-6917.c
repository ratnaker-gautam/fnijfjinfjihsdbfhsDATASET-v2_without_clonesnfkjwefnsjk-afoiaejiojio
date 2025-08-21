//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
/*
 * C Resume Parsing System
 *
 * This program takes in a resume as input and outputs the
 * relevant information in a structured format.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_SKILLS_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

void parse_resume(char* resume_text) {
    Resume resume;

    // Extract name
    char* name = strtok(resume_text, "\n");
    strncpy(resume.name, name, MAX_NAME_LENGTH);

    // Extract skills
    char* skills = strtok(NULL, "\n");
    strncpy(resume.skills, skills, MAX_SKILLS_LENGTH);

    // Extract experience
    char* experience = strtok(NULL, "\n");
    strncpy(resume.experience, experience, MAX_EXPERIENCE_LENGTH);

    // Print resume information
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
}

int main() {
    char resume_text[] = "John Doe\n"
                        "Programming, Writing, Communication\n"
                        "10 years of experience in software development";

    parse_resume(resume_text);

    return 0;
}