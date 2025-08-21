//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 10000

struct resume {
    char name[50];
    char email[100];
    char phone[20];
    char address[200];
    char education[200];
    char work_experience[200];
    char skills[200];
};

int main() {
    FILE *fp;
    char line[MAX_RESUME_LENGTH];
    char *token;
    struct resume resume;

    memset(&resume, 0, sizeof(resume));

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_RESUME_LENGTH, fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL) {
            if (strcmp(token, "Name") == 0) {
                strcpy(resume.name, strtok(NULL, ":"));
            } else if (strcmp(token, "Email") == 0) {
                strcpy(resume.email, strtok(NULL, ":"));
            } else if (strcmp(token, "Phone") == 0) {
                strcpy(resume.phone, strtok(NULL, ":"));
            } else if (strcmp(token, "Address") == 0) {
                strcpy(resume.address, strtok(NULL, ":"));
            } else if (strcmp(token, "Education") == 0) {
                strcpy(resume.education, strtok(NULL, ":"));
            } else if (strcmp(token, "Work Experience") == 0) {
                strcpy(resume.work_experience, strtok(NULL, ":"));
            } else if (strcmp(token, "Skills") == 0) {
                strcpy(resume.skills, strtok(NULL, ":"));
            }
        }
    }

    fclose(fp);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);
    printf("Skills: %s\n", resume.skills);

    return 0;
}