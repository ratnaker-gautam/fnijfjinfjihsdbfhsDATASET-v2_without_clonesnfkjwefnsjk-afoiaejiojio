//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct resume {
    char name[100];
    char address[100];
    char phone[20];
    char email[100];
    char job[100];
    char education[100];
    char experience[100];
} Resume;

int main() {
    Resume resume;
    char line[100];
    FILE *fp = fopen("resume.txt", "r");
    
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 6) == 0) {
            strcpy(resume.name, line + 7);
        } else if (strncmp(line, "Address:", 9) == 0) {
            strcpy(resume.address, line + 10);
        } else if (strncmp(line, "Phone:", 7) == 0) {
            strcpy(resume.phone, line + 8);
        } else if (strncmp(line, "Email:", 7) == 0) {
            strcpy(resume.email, line + 8);
        } else if (strncmp(line, "Job:", 4) == 0) {
            strcpy(resume.job, line + 5);
        } else if (strncmp(line, "Education:", 10) == 0) {
            strcpy(resume.education, line + 11);
        } else if (strncmp(line, "Experience:", 10) == 0) {
            strcpy(resume.experience, line + 11);
        }
    }
    
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Job: %s\n", resume.job);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    
    fclose(fp);
    return 0;
}