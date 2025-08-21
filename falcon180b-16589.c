//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_COMPANY_LENGTH 100
#define MAX_POSITION_LENGTH 100
#define MAX_EDUCATION_LENGTH 100
#define MAX_SKILL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char position[MAX_POSITION_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char skill[MAX_SKILL_LENGTH];
} Resume;

int main() {
    FILE *fp;
    char line[256];
    Resume resume;

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, 256, fp)!= NULL) {
        int i = 0;
        char *token;

        if (line[0] == '\n') {
            continue;
        }

        token = strtok(line, ": ");

        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name:") == 0) {
            token = strtok(NULL, ": ");
            strcpy(resume.name, token);
        } else if (strcmp(token, "Company:") == 0) {
            token = strtok(NULL, ": ");
            strcpy(resume.company, token);
        } else if (strcmp(token, "Position:") == 0) {
            token = strtok(NULL, ": ");
            strcpy(resume.position, token);
        } else if (strcmp(token, "Education:") == 0) {
            token = strtok(NULL, ": ");
            strcpy(resume.education, token);
        } else if (strcmp(token, "Skill:") == 0) {
            token = strtok(NULL, ": ");
            strcpy(resume.skill, token);
        }
    }

    fclose(fp);

    printf("Name: %s\n", resume.name);
    printf("Company: %s\n", resume.company);
    printf("Position: %s\n", resume.position);
    printf("Education: %s\n", resume.education);
    printf("Skill: %s\n", resume.skill);

    return 0;
}