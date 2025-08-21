//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_TITLE_LENGTH 100
#define MAX_COMPANY_LENGTH 100
#define MAX_EDUCATION_LENGTH 100
#define MAX_SKILL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char title[MAX_TITLE_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char skill[MAX_SKILL_LENGTH];
} Candidate;

int main() {

    FILE *fp;
    Candidate candidate;
    char line[1000];
    int count = 0;

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("File not found\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {

        if (count == 0) {
            strcpy(candidate.name, line);
            count++;
        } else if (count == 1) {
            strcpy(candidate.title, line);
            count++;
        } else if (count == 2) {
            strcpy(candidate.company, line);
            count++;
        } else if (count == 3) {
            strcpy(candidate.education, line);
            count++;
        } else if (count == 4) {
            strcpy(candidate.skill, line);
            count = 0;
        }
    }

    fclose(fp);

    printf("Name: %s\n", candidate.name);
    printf("Title: %s\n", candidate.title);
    printf("Company: %s\n", candidate.company);
    printf("Education: %s\n", candidate.education);
    printf("Skill: %s\n", candidate.skill);

    return 0;
}