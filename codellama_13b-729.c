//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_ADDRESS_LENGTH 100
#define MAX_EDUCATION_LENGTH 50
#define MAX_SKILLS_LENGTH 50
#define MAX_EXPERIENCE_LENGTH 50

struct resume {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
};

void parse_resume(struct resume* resume) {
    char line[100];
    char* token;
    char* next_token;
    char* prev_token;
    int line_num = 0;

    while (fgets(line, 100, stdin) != NULL) {
        line_num++;
        token = strtok(line, " ");
        prev_token = NULL;

        while (token != NULL) {
            next_token = strtok(NULL, " ");
            if (prev_token != NULL) {
                if (strcmp(prev_token, "Name") == 0) {
                    strcpy(resume->name, token);
                } else if (strcmp(prev_token, "Email") == 0) {
                    strcpy(resume->email, token);
                } else if (strcmp(prev_token, "Phone") == 0) {
                    strcpy(resume->phone, token);
                } else if (strcmp(prev_token, "Address") == 0) {
                    strcpy(resume->address, token);
                } else if (strcmp(prev_token, "Education") == 0) {
                    strcpy(resume->education, token);
                } else if (strcmp(prev_token, "Skills") == 0) {
                    strcpy(resume->skills, token);
                } else if (strcmp(prev_token, "Experience") == 0) {
                    strcpy(resume->experience, token);
                }
            }
            prev_token = token;
            token = next_token;
        }
    }
}

int main() {
    struct resume resume;

    parse_resume(&resume);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);

    return 0;
}