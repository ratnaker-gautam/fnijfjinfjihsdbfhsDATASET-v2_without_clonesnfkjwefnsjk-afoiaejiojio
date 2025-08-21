//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of resumes to parse
#define MAX_RESUMES 100

// Define the maximum length of a resume in characters
#define MAX_RESUME_LENGTH 1000

// Define the maximum number of skills to extract per resume
#define MAX_SKILLS_PER_RESUME 10

// Define the maximum length of a skill in characters
#define MAX_SKILL_LENGTH 50

// Define the structure of a resume
typedef struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char summary[200];
    char skills[MAX_SKILLS_PER_RESUME][MAX_SKILL_LENGTH];
    int num_skills;
} Resume;

// Define the function to parse a resume
Resume parse_resume(char *resume_text) {
    Resume resume;

    // Initialize the resume
    memset(&resume, 0, sizeof(Resume));

    // Parse the name
    char *name_start = strstr(resume_text, "Name:");
    if (name_start != NULL) {
        char *name_end = strchr(name_start, '\n');
        if (name_end != NULL) {
            strncpy(resume.name, name_start + 5, name_end - name_start - 5);
        }
    }

    // Parse the email
    char *email_start = strstr(resume_text, "Email:");
    if (email_start != NULL) {
        char *email_end = strchr(email_start, '\n');
        if (email_end != NULL) {
            strncpy(resume.email, email_start + 6, email_end - email_start - 6);
        }
    }

    // Parse the phone
    char *phone_start = strstr(resume_text, "Phone:");
    if (phone_start != NULL) {
        char *phone_end = strchr(phone_start, '\n');
        if (phone_end != NULL) {
            strncpy(resume.phone, phone_start + 6, phone_end - phone_start - 6);
        }
    }

    // Parse the address
    char *address_start = strstr(resume_text, "Address:");
    if (address_start != NULL) {
        char *address_end = strchr(address_start, '\n');
        if (address_end != NULL) {
            strncpy(resume.address, address_start + 8, address_end - address_start - 8);
        }
    }

    // Parse the summary
    char *summary_start = strstr(resume_text, "Summary:");
    if (summary_start != NULL) {
        char *summary_end = strchr(summary_start, '\n');
        if (summary_end != NULL) {
            strncpy(resume.summary, summary_start + 8, summary_end - summary_start - 8);
        }
    }

    // Parse the skills
    char *skills_start = strstr(resume_text, "Skills:");
    if (skills_start != NULL) {
        char *skills_end = strstr(skills_start, "\n\n");
        if (skills_end != NULL) {
            char *skill_start = skills_start + 7;
            int skill_index = 0;
            while (skill_start < skills_end && skill_index < MAX_SKILLS_PER_RESUME) {
                char *skill_end = strchr(skill_start, '\n');
                if (skill_end != NULL) {
                    strncpy(resume.skills[skill_index], skill_start, skill_end - skill_start);
                    resume.skills[skill_index][skill_end - skill_start] = '\0';
                    skill_index++;
                    skill_start = skill_end + 1;
                }
            }
            resume.num_skills = skill_index;
        }
    }

    // Return the resume
    return resume;
}

// Define the function to print a resume
void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);
    printf("Skills: ");
    for (int i = 0; i < resume.num_skills; i++) {
        printf("%s, ", resume.skills[i]);
    }
    printf("\n\n");
}

// Define the main function
int main() {
    // Define the array of resumes
    Resume resumes[MAX_RESUMES];

    // Parse the resumes
    for (int i = 0; i < MAX_RESUMES; i++) {
        char resume_text[MAX_RESUME_LENGTH];
        printf("Enter resume %d (max %d characters): ", i + 1, MAX_RESUME_LENGTH);
        fgets(resume_text, MAX_RESUME_LENGTH, stdin);
        resumes[i] = parse_resume(resume_text);
    }

    // Print the resumes
    for (int i = 0; i < MAX_RESUMES; i++) {
        print_resume(resumes[i]);
    }

    // Return 0
    return 0;
}