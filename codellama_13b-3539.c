//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: real-life
/*
 * Unique C Resume Parsing System Example Program
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024

// Structure to store resume data
typedef struct {
    char name[256];
    char email[256];
    char phone[256];
    char address[256];
    char summary[256];
    char experience[256];
    char education[256];
    char skills[256];
} ResumeData;

// Function to parse resume data from a file
void parse_resume(ResumeData *resume, FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        // Parse name
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %s", resume->name);
        }

        // Parse email
        if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %s", resume->email);
        }

        // Parse phone
        if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %s", resume->phone);
        }

        // Parse address
        if (strstr(line, "Address:") != NULL) {
            sscanf(line, "Address: %s", resume->address);
        }

        // Parse summary
        if (strstr(line, "Summary:") != NULL) {
            sscanf(line, "Summary: %s", resume->summary);
        }

        // Parse experience
        if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %s", resume->experience);
        }

        // Parse education
        if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %s", resume->education);
        }

        // Parse skills
        if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %s", resume->skills);
        }
    }
}

int main() {
    // Open resume file
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Create a resume data structure
    ResumeData resume;

    // Parse resume data
    parse_resume(&resume, file);

    // Print resume data
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);

    // Close resume file
    fclose(file);

    return 0;
}