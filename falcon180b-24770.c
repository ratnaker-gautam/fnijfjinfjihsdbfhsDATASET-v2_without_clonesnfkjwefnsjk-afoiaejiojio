//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the structure of the resume
typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char education[100];
    char work_experience[100];
} Resume;

// Function to parse the resume
Resume parse_resume(char* resume_text) {
    Resume resume;
    char* token;
    char* line = strtok(resume_text, "\n");

    while(line!= NULL) {
        // Extract name
        if(strstr(line, "Name:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.name, token);
        }
        // Extract address
        else if(strstr(line, "Address:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.address, token);
        }
        // Extract phone number
        else if(strstr(line, "Phone:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.phone, token);
        }
        // Extract email
        else if(strstr(line, "Email:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.email, token);
        }
        // Extract education
        else if(strstr(line, "Education:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.education, token);
        }
        // Extract work experience
        else if(strstr(line, "Work Experience:")!= NULL) {
            token = strtok(line, " ");
            strcpy(resume.work_experience, token);
        }
        line = strtok(NULL, "\n");
    }

    return resume;
}

// Function to print the resume
void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);
}

// Main function
int main() {
    char resume_text[1000];
    Resume resume;

    // Read the resume from a file
    FILE* fp = fopen("resume.txt", "r");
    if(fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }
    fgets(resume_text, 1000, fp);
    fclose(fp);

    // Parse the resume
    resume = parse_resume(resume_text);

    // Print the resume
    print_resume(resume);

    return 0;
}