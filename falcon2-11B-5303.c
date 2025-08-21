//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
    char name[100];
    char address[100];
    char email[100];
    char phone[20];
    char education[100];
    char experience[100];
    char skills[100];
};

void parseResume(FILE *fp) {
    struct Resume resume;
    char line[200];
    
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(resume.name, line + 6);
        } else if (strstr(line, "Address:")!= NULL) {
            strcpy(resume.address, line + 9);
        } else if (strstr(line, "Email:")!= NULL) {
            strcpy(resume.email, line + 8);
        } else if (strstr(line, "Phone:")!= NULL) {
            strcpy(resume.phone, line + 9);
        } else if (strstr(line, "Education:")!= NULL) {
            strcpy(resume.education, line + 12);
        } else if (strstr(line, "Experience:")!= NULL) {
            strcpy(resume.experience, line + 13);
        } else if (strstr(line, "Skills:")!= NULL) {
            strcpy(resume.skills, line + 11);
        }
    }
    
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    
    parseResume(fp);
    
    fclose(fp);
    
    return 0;
}