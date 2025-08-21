//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_EDUCATION_LENGTH 50
#define MAX_WORK_EXPERIENCE_LENGTH 100
#define MAX_SKILLS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char work_experience[MAX_WORK_EXPERIENCE_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

Resume parse_resume(FILE *file) {
    Resume resume;
    char buffer[MAX_NAME_LENGTH];
    char *token;
    int section = 0;

    while (fgets(buffer, MAX_NAME_LENGTH, file)!= NULL) {
        if (section == 0) {
            strcpy(resume.name, buffer);
        } else if (section == 1) {
            strcpy(resume.education, buffer);
        } else if (section == 2) {
            strcpy(resume.work_experience, buffer);
        } else if (section == 3) {
            strcpy(resume.skills, buffer);
        }

        if (buffer[0] == '#') {
            section++;
        }
    }

    return resume;
}

int main() {
    FILE *file;
    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    Resume resume = parse_resume(file);

    printf("Name: %s\n", resume.name);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);
    printf("Skills: %s\n", resume.skills);

    fclose(file);

    return 0;
}