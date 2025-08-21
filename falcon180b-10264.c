//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_RESUME_LENGTH 100

typedef struct {
    char name[MAX_WORD_LENGTH];
    char address[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
} Resume;

Resume parseResume(char *input) {
    Resume resume;
    char *line = strtok(input, "\n");
    while (line!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(resume.name, line + 6);
        } else if (strstr(line, "Address:")!= NULL) {
            strcpy(resume.address, line + 9);
        } else if (strstr(line, "Phone:")!= NULL) {
            strcpy(resume.phone, line + 7);
        } else if (strstr(line, "Email:")!= NULL) {
            strcpy(resume.email, line + 7);
        } else if (strstr(line, "Education:")!= NULL) {
            strcpy(resume.education, line + 10);
        } else if (strstr(line, "Experience:")!= NULL) {
            strcpy(resume.experience, line + 11);
        }
        line = strtok(NULL, "\n");
    }
    return resume;
}

void printResume(Resume resume) {
    printf("Name: %s\nAddress: %s\nPhone: %s\nEmail: %s\nEducation: %s\nExperience: %s\n", resume.name, resume.address, resume.phone, resume.email, resume.education, resume.experience);
}

int main() {
    char input[MAX_RESUME_LENGTH];
    fgets(input, MAX_RESUME_LENGTH, stdin);
    Resume resume = parseResume(input);
    printResume(resume);
    return 0;
}