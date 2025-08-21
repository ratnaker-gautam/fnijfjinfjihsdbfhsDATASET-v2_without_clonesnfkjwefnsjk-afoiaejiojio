//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 10000 // Maximum length of resume

// Structure to store resume data
typedef struct {
    char name[50];
    char email[100];
    char phone[20];
    char address[200];
    char education[MAX_RESUME_LENGTH];
    char experience[MAX_RESUME_LENGTH];
} Resume;

// Function to parse education section
void parseEducation(char* education, Resume* resume) {
    char degree[50];
    char university[100];
    char year[10];
    char* token = strtok(education, ",");

    while (token!= NULL) {
        strcpy(degree, token);
        token = strtok(NULL, ",");
        strcpy(university, token);
        token = strtok(NULL, ",");
        strcpy(year, token);

        sprintf(resume->education + strlen(resume->education), "%s, %s, %s\n", degree, university, year);

        token = strtok(NULL, ",");
    }
}

// Function to parse experience section
void parseExperience(char* experience, Resume* resume) {
    char company[100];
    char position[50];
    char year[10];
    char* token = strtok(experience, ",");

    while (token!= NULL) {
        strcpy(company, token);
        token = strtok(NULL, ",");
        strcpy(position, token);
        token = strtok(NULL, ",");
        strcpy(year, token);

        sprintf(resume->experience + strlen(resume->experience), "%s, %s, %s\n", company, position, year);

        token = strtok(NULL, ",");
    }
}

// Function to parse resume
void parseResume(char* resumeStr, Resume* resume) {
    char* token = strtok(resumeStr, ",");

    while (token!= NULL) {
        if (strcmp(token, "name") == 0) {
            strcpy(resume->name, strtok(NULL, ","));
        } else if (strcmp(token, "email") == 0) {
            strcpy(resume->email, strtok(NULL, ","));
        } else if (strcmp(token, "phone") == 0) {
            strcpy(resume->phone, strtok(NULL, ","));
        } else if (strcmp(token, "address") == 0) {
            strcpy(resume->address, strtok(NULL, ","));
        } else if (strcmp(token, "education") == 0) {
            parseEducation(strtok(NULL, ","), resume);
        } else if (strcmp(token, "experience") == 0) {
            parseExperience(strtok(NULL, ","), resume);
        }

        token = strtok(NULL, ",");
    }
}

int main() {
    Resume resume;
    char resumeStr[MAX_RESUME_LENGTH];

    // Example resume string
    strcpy(resumeStr, "name,John Doe,email,john.doe@example.com,phone,555-555-5555,address,123 Main St.,education,BS Computer Science,MIT,2005,experience,Software Engineer,Google,2010-2015");

    parseResume(resumeStr, &resume);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}