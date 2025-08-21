//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NAME_LENGTH 50
#define MAX_EDUCATION_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 100
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    char skills[MAX_SKILL_LENGTH];
} Resume;

Resume parseResume(char* input) {
    Resume resume;
    char* line = strtok(input, "\n");
    while (line!= NULL) {
        if (strncmp(line, "Name", strlen("Name")) == 0) {
            strcpy(resume.name, line + strlen("Name: "));
        } else if (strncmp(line, "Education", strlen("Education")) == 0) {
            strcpy(resume.education, line + strlen("Education: "));
        } else if (strncmp(line, "Experience", strlen("Experience")) == 0) {
            strcpy(resume.experience, line + strlen("Experience: "));
        } else if (strncmp(line, "Skills", strlen("Skills")) == 0) {
            strcpy(resume.skills, line + strlen("Skills: "));
        }
        line = strtok(NULL, "\n");
    }
    return resume;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter your resume:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    Resume resume = parseResume(input);
    printResume(resume);
    return 0;
}