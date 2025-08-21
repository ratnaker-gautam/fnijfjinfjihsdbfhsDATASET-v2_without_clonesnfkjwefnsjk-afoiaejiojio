//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_NAME_LENGTH 50
#define MAX_SKILL_LENGTH 50
#define MAX_EDUCATION_LENGTH 100
#define MAX_WORK_EXPERIENCE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILL_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char work_experience[MAX_WORK_EXPERIENCE_LENGTH];
} Resume;

Resume parse_resume(char* input) {
    Resume resume;
    char* token = strtok(input, "\n");
    int i = 0;

    while (token!= NULL) {
        if (i == 0) {
            strcpy(resume.name, token);
        } else if (i == 1) {
            strcpy(resume.skills, token);
        } else if (i == 2) {
            strcpy(resume.education, token);
        } else if (i == 3) {
            strcpy(resume.work_experience, token);
        }
        i++;
        token = strtok(NULL, "\n");
    }

    return resume;
}

void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);
}

int main() {
    char input[MAX_RESUME_LENGTH];
    printf("Enter your resume:\n");
    fgets(input, MAX_RESUME_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    Resume resume = parse_resume(input);
    print_resume(resume);

    return 0;
}