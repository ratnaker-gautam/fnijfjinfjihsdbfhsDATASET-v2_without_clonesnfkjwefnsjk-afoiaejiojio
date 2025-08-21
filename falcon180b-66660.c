//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_NAME_SIZE 64
#define MAX_COMPANY_SIZE 64
#define MAX_POSITION_SIZE 64
#define MAX_EDUCATION_SIZE 64
#define MAX_SKILL_SIZE 64

typedef struct {
    char name[MAX_NAME_SIZE];
    char company[MAX_COMPANY_SIZE];
    char position[MAX_POSITION_SIZE];
    char education[MAX_EDUCATION_SIZE];
    char skills[MAX_SKILL_SIZE];
} Resume;

Resume parseResume(char* buffer) {
    Resume resume;
    char* line = strtok(buffer, "\n");
    while (line!= NULL) {
        if (strlen(line) > MAX_LINE_SIZE) {
            printf("Line too long: %s\n", line);
            exit(1);
        }
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(resume.name, line + 6);
        } else if (strncmp(line, "Company:", 8) == 0) {
            strcpy(resume.company, line + 9);
        } else if (strncmp(line, "Position:", 9) == 0) {
            strcpy(resume.position, line + 10);
        } else if (strncmp(line, "Education:", 9) == 0) {
            strcpy(resume.education, line + 10);
        } else if (strncmp(line, "Skills:", 6) == 0) {
            strcpy(resume.skills, line + 7);
        }
        line = strtok(NULL, "\n");
    }
    return resume;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Company: %s\n", resume.company);
    printf("Position: %s\n", resume.position);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    char buffer[MAX_LINE_SIZE];
    printf("Enter your resume:\n");
    fgets(buffer, MAX_LINE_SIZE, stdin);
    Resume resume = parseResume(buffer);
    printResume(resume);
    return 0;
}