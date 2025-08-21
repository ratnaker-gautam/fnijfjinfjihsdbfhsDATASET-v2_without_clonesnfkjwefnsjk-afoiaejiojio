//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NAME_LENGTH 50
#define MAX_COMPANY_LENGTH 100
#define MAX_POSITION_LENGTH 100
#define MAX_EDUCATION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char position[MAX_POSITION_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
} Resume;

Resume parseResume(FILE *fp) {
    Resume resume = {0};
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(resume.name, line + strlen("Name:"));
        } else if (strstr(line, "Company:")!= NULL) {
            strcpy(resume.company, line + strlen("Company:"));
        } else if (strstr(line, "Position:")!= NULL) {
            strcpy(resume.position, line + strlen("Position:"));
        } else if (strstr(line, "Education:")!= NULL) {
            strcpy(resume.education, line + strlen("Education:"));
        }
    }

    return resume;
}

int main() {
    FILE *fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    Resume resume = parseResume(fp);

    printf("Name: %s\n", resume.name);
    printf("Company: %s\n", resume.company);
    printf("Position: %s\n", resume.position);
    printf("Education: %s\n", resume.education);

    fclose(fp);

    return 0;
}