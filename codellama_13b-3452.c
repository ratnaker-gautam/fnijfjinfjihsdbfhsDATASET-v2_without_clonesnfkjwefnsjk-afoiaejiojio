//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: genius
// Genius C Resume Parsing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct for resume information
struct resume_info {
    char name[50];
    char email[50];
    char phone[50];
    char job_title[50];
    char experience[50];
    char education[50];
    char skills[50];
};

// Function to parse resume information from a file
void parse_resume(struct resume_info *resume, char *file_name) {
    // Open file
    FILE *fp = fopen(file_name, "r");

    // Check if file opened successfully
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Read file line by line
    char line[100];
    while (fgets(line, 100, fp) != NULL) {
        // Check if line contains name
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %s", resume->name);
        }

        // Check if line contains email
        if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %s", resume->email);
        }

        // Check if line contains phone number
        if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %s", resume->phone);
        }

        // Check if line contains job title
        if (strstr(line, "Job Title:") != NULL) {
            sscanf(line, "Job Title: %s", resume->job_title);
        }

        // Check if line contains experience
        if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %s", resume->experience);
        }

        // Check if line contains education
        if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %s", resume->education);
        }

        // Check if line contains skills
        if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %s", resume->skills);
        }
    }

    // Close file
    fclose(fp);
}

// Function to print resume information
void print_resume(struct resume_info *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Job Title: %s\n", resume->job_title);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
}

int main() {
    // Initialize resume structure
    struct resume_info resume;

    // Parse resume file
    parse_resume(&resume, "resume.txt");

    // Print resume information
    print_resume(&resume);

    return 0;
}