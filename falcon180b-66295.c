//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_RESUME_SIZE 10000

typedef struct {
    char name[50];
    char email[100];
    char phone[20];
    char address[200];
    char education[200];
    char work_experience[200];
} Resume;

Resume parse_resume(char* resume_text) {
    Resume result;
    memset(&result, 0, sizeof(Resume));

    char* token = strtok(resume_text, "\n");
    while (token!= NULL) {
        if (strncmp(token, "Name:", 5) == 0) {
            strncpy(result.name, token + 6, sizeof(result.name) - 1);
        } else if (strncmp(token, "Email:", 6) == 0) {
            strncpy(result.email, token + 7, sizeof(result.email) - 1);
        } else if (strncmp(token, "Phone:", 6) == 0) {
            strncpy(result.phone, token + 7, sizeof(result.phone) - 1);
        } else if (strncmp(token, "Address:", 8) == 0) {
            strncpy(result.address, token + 9, sizeof(result.address) - 1);
        } else if (strncmp(token, "Education:", 9) == 0) {
            strncpy(result.education, token + 10, sizeof(result.education) - 1);
        } else if (strncmp(token, "Work Experience:", 15) == 0) {
            strncpy(result.work_experience, token + 16, sizeof(result.work_experience) - 1);
        }

        token = strtok(NULL, "\n");
    }

    return result;
}

int main() {
    char resume_text[MAX_RESUME_SIZE];
    fgets(resume_text, MAX_RESUME_SIZE, stdin);

    Resume parsed_resume = parse_resume(resume_text);

    printf("Name: %s\n", parsed_resume.name);
    printf("Email: %s\n", parsed_resume.email);
    printf("Phone: %s\n", parsed_resume.phone);
    printf("Address: %s\n", parsed_resume.address);
    printf("Education: %s\n", parsed_resume.education);
    printf("Work Experience: %s\n", parsed_resume.work_experience);

    return 0;
}