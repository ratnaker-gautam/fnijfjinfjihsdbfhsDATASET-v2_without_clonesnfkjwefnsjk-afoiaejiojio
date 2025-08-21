//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 1000

// Structure to store resume data
typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char skills[200];
    char experience[200];
    char education[200];
} Resume;

// Function to parse a resume
Resume parse_resume(char *resume_text) {
    Resume resume;

    // Parse name
    char *start_name = strstr(resume_text, "Name:");
    if (start_name != NULL) {
        char *end_name = strchr(start_name, '\n');
        if (end_name != NULL) {
            strncpy(resume.name, start_name + 5, end_name - start_name - 5);
            resume.name[end_name - start_name - 5] = '\0';
        }
    }

    // Parse email
    char *start_email = strstr(resume_text, "Email:");
    if (start_email != NULL) {
        char *end_email = strchr(start_email, '\n');
        if (end_email != NULL) {
            strncpy(resume.email, start_email + 6, end_email - start_email - 6);
            resume.email[end_email - start_email - 6] = '\0';
        }
    }

    // Parse phone
    char *start_phone = strstr(resume_text, "Phone:");
    if (start_phone != NULL) {
        char *end_phone = strchr(start_phone, '\n');
        if (end_phone != NULL) {
            strncpy(resume.phone, start_phone + 6, end_phone - start_phone - 6);
            resume.phone[end_phone - start_phone - 6] = '\0';
        }
    }

    // Parse address
    char *start_address = strstr(resume_text, "Address:");
    if (start_address != NULL) {
        char *end_address = strchr(start_address, '\n');
        if (end_address != NULL) {
            strncpy(resume.address, start_address + 8, end_address - start_address - 8);
            resume.address[end_address - start_address - 8] = '\0';
        }
    }

    // Parse skills
    char *start_skills = strstr(resume_text, "Skills:");
    if (start_skills != NULL) {
        char *end_skills = strchr(start_skills, '\n');
        if (end_skills != NULL) {
            strncpy(resume.skills, start_skills + 7, end_skills - start_skills - 7);
            resume.skills[end_skills - start_skills - 7] = '\0';
        }
    }

    // Parse experience
    char *start_experience = strstr(resume_text, "Experience:");
    if (start_experience != NULL) {
        char *end_experience = strchr(start_experience, '\n');
        if (end_experience != NULL) {
            strncpy(resume.experience, start_experience + 11, end_experience - start_experience - 11);
            resume.experience[end_experience - start_experience - 11] = '\0';
        }
    }

    // Parse education
    char *start_education = strstr(resume_text, "Education:");
    if (start_education != NULL) {
        char *end_education = strchr(start_education, '\n');
        if (end_education != NULL) {
            strncpy(resume.education, start_education + 10, end_education - start_education - 10);
            resume.education[end_education - start_education - 10] = '\0';
        }
    }

    return resume;
}

// Function to print a resume
void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
}

int main() {
    // Read resume from file
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    char resume_text[MAX_RESUME_LENGTH];
    fread(resume_text, MAX_RESUME_LENGTH, 1, fp);
    fclose(fp);

    // Parse resume
    Resume resume = parse_resume(resume_text);

    // Print resume
    print_resume(resume);

    return 0;
}