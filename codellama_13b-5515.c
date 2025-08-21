//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
// Resume Parsing System

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 100
#define MAX_SKILLS_LEN 100
#define MAX_EXPERIENCE_LEN 100
#define MAX_EDUCATION_LEN 100

// Resume structure
struct Resume {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN];
    char experience[MAX_EXPERIENCE_LEN];
    char education[MAX_EDUCATION_LEN];
};

// Function to parse a resume
void parse_resume(char *resume_text) {
    struct Resume resume;
    char *name, *skills, *experience, *education;

    // Extract name
    name = strtok(resume_text, " ");
    strncpy(resume.name, name, MAX_NAME_LEN);

    // Extract skills
    skills = strtok(NULL, " ");
    strncpy(resume.skills, skills, MAX_SKILLS_LEN);

    // Extract experience
    experience = strtok(NULL, " ");
    strncpy(resume.experience, experience, MAX_EXPERIENCE_LEN);

    // Extract education
    education = strtok(NULL, " ");
    strncpy(resume.education, education, MAX_EDUCATION_LEN);

    // Print resume
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
}

int main() {
    char resume_text[] = "John Doe, Software Engineer, 5 years of experience, Computer Science degree";
    parse_resume(resume_text);
    return 0;
}