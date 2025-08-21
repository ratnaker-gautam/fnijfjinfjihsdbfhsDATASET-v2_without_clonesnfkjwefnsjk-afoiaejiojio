//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 1000

struct resume {
    char name[MAX_RESUME_LENGTH];
    char title[MAX_RESUME_LENGTH];
    char company[MAX_RESUME_LENGTH];
    char address[MAX_RESUME_LENGTH];
    char email[MAX_RESUME_LENGTH];
    char phone[MAX_RESUME_LENGTH];
    char skills[MAX_RESUME_LENGTH];
    char education[MAX_RESUME_LENGTH];
    char work_experience[MAX_RESUME_LENGTH];
};

int parse_resume(char* resume_data, struct resume* resume) {
    char* token;
    token = strtok(resume_data, "\n");
    while (token!= NULL) {
        if (strncmp(token, "Name: ", 6) == 0) {
            strncpy(resume->name, token + 6, strlen(token) - 6);
        } else if (strncmp(token, "Title: ", 6) == 0) {
            strncpy(resume->title, token + 6, strlen(token) - 6);
        } else if (strncmp(token, "Company: ", 8) == 0) {
            strncpy(resume->company, token + 8, strlen(token) - 8);
        } else if (strncmp(token, "Address: ", 8) == 0) {
            strncpy(resume->address, token + 8, strlen(token) - 8);
        } else if (strncmp(token, "Email: ", 6) == 0) {
            strncpy(resume->email, token + 6, strlen(token) - 6);
        } else if (strncmp(token, "Phone: ", 6) == 0) {
            strncpy(resume->phone, token + 6, strlen(token) - 6);
        } else if (strncmp(token, "Skills: ", 7) == 0) {
            strncpy(resume->skills, token + 7, strlen(token) - 7);
        } else if (strncmp(token, "Education: ", 11) == 0) {
            strncpy(resume->education, token + 11, strlen(token) - 11);
        } else if (strncmp(token, "Work Experience: ", 19) == 0) {
            strncpy(resume->work_experience, token + 19, strlen(token) - 19);
        } else {
            token = strtok(NULL, "\n");
        }
    }
    return 0;
}

int main() {
    char resume_data[] = "Name: John Doe\nTitle: Software Engineer\nCompany: ABC Corp\nAddress: 123 Main St\nEmail: johndoe@example.com\nPhone: 555-123-4567\nSkills: C++, Java, Python\nEducation: Bachelor's Degree in Computer Science from XYZ University\nWork Experience: Software Engineer at ABC Corp, 2018 - present";
    struct resume resume;
    parse_resume(resume_data, &resume);
    printf("Name: %s\nTitle: %s\nCompany: %s\nAddress: %s\nEmail: %s\nPhone: %s\nSkills: %s\nEducation: %s\nWork Experience: %s\n", resume.name, resume.title, resume.company, resume.address, resume.email, resume.phone, resume.skills, resume.education, resume.work_experience);
    return 0;
}