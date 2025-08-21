//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_RESUME_LEN 10000
#define MAX_SKILL_LEN 100

typedef struct {
    char name[MAX_LINE_LEN];
    char email[MAX_LINE_LEN];
    char skills[MAX_RESUME_LEN];
    char education[MAX_RESUME_LEN];
    char experience[MAX_RESUME_LEN];
} Resume;

int main() {
    Resume resume;
    char line[MAX_LINE_LEN];
    char *token;
    int line_count = 0;
    int resume_count = 0;
    FILE *fp;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)) {
        line_count++;
        token = strtok(line, ",");
        if (token == NULL) {
            break;
        }
        if (line_count == 1) {
            strcpy(resume.name, token);
        } else if (line_count == 2) {
            strcpy(resume.email, token);
        } else if (line_count == 3) {
            strcpy(resume.skills, token);
        } else if (line_count == 4) {
            strcpy(resume.education, token);
        } else if (line_count == 5) {
            strcpy(resume.experience, token);
        }
    }

    fclose(fp);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Skills: %s\n", resume.skills);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}