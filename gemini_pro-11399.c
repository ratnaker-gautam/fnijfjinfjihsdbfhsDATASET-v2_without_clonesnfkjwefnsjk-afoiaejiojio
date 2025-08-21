//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of resumes that can be parsed
#define MAX_RESUMES 10

// Define the maximum length of a resume
#define MAX_RESUME_LENGTH 1024

// Define the maximum number of skills that can be extracted from a resume
#define MAX_SKILLS 10

// Define the structure of a resume
typedef struct resume {
    char name[100];
    char email[100];
    char phone[100];
    char address[100];
    char skills[MAX_SKILLS][100];
    int num_skills;
} resume;

// Define the function to parse a resume
int parse_resume(char *resume_text, resume *resume) {
    // Initialize the resume
    memset(resume, 0, sizeof(resume));

    // Parse the name
    char *name_start = strstr(resume_text, "Name:");
    if (name_start == NULL) {
        return -1;
    }
    char *name_end = strchr(name_start, '\n');
    if (name_end == NULL) {
        return -1;
    }
    strncpy(resume->name, name_start + 5, name_end - name_start - 5);

    // Parse the email
    char *email_start = strstr(resume_text, "Email:");
    if (email_start == NULL) {
        return -1;
    }
    char *email_end = strchr(email_start, '\n');
    if (email_end == NULL) {
        return -1;
    }
    strncpy(resume->email, email_start + 6, email_end - email_start - 6);

    // Parse the phone
    char *phone_start = strstr(resume_text, "Phone:");
    if (phone_start == NULL) {
        return -1;
    }
    char *phone_end = strchr(phone_start, '\n');
    if (phone_end == NULL) {
        return -1;
    }
    strncpy(resume->phone, phone_start + 6, phone_end - phone_start - 6);

    // Parse the address
    char *address_start = strstr(resume_text, "Address:");
    if (address_start == NULL) {
        return -1;
    }
    char *address_end = strchr(address_start, '\n');
    if (address_end == NULL) {
        return -1;
    }
    strncpy(resume->address, address_start + 8, address_end - address_start - 8);

    // Parse the skills
    char *skills_start = strstr(resume_text, "Skills:");
    if (skills_start == NULL) {
        return -1;
    }
    char *skills_end = strchr(skills_start, '\n');
    if (skills_end == NULL) {
        return -1;
    }
    char *skill_start = skills_start + 7;
    while (skill_start < skills_end) {
        char *skill_end = strchr(skill_start, ',');
        if (skill_end == NULL) {
            skill_end = skills_end;
        }
        strncpy(resume->skills[resume->num_skills], skill_start, skill_end - skill_start);
        resume->num_skills++;
        skill_start = skill_end + 1;
    }

    // Return 0 if the resume was parsed successfully
    return 0;
}

// Define the main function
int main() {
    // Create an array of resumes
    resume resumes[MAX_RESUMES];

    // Parse the resumes
    for (int i = 0; i < MAX_RESUMES; i++) {
        char resume_text[MAX_RESUME_LENGTH];
        printf("Enter resume %d (type 'quit' to quit):\n", i + 1);
        while (fgets(resume_text, MAX_RESUME_LENGTH, stdin) != NULL) {
            if (strcmp(resume_text, "quit\n") == 0) {
                break;
            }
            if (parse_resume(resume_text, &resumes[i]) == 0) {
                printf("Resume %d parsed successfully!\n", i + 1);
            } else {
                printf("Error parsing resume %d!\n", i + 1);
            }
        }
    }

    // Print the resumes
    for (int i = 0; i < MAX_RESUMES; i++) {
        if (resumes[i].name[0] != '\0') {
            printf("\nResume %d:\n", i + 1);
            printf("Name: %s\n", resumes[i].name);
            printf("Email: %s\n", resumes[i].email);
            printf("Phone: %s\n", resumes[i].phone);
            printf("Address: %s\n", resumes[i].address);
            printf("Skills:\n");
            for (int j = 0; j < resumes[i].num_skills; j++) {
                printf(" - %s\n", resumes[i].skills[j]);
            }
        }
    }

    return 0;
}