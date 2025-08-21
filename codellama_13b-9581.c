//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
/*
 * C Resume Parsing System
 * Author: [Your Name]
 * Date: [Current Date]
 * Description: A program that parses a resume and extracts relevant information.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a resume
typedef struct {
    char* name;
    char* email;
    char* phone;
    char* summary;
    char* education;
    char* experience;
    char* skills;
} Resume;

// Function to parse a resume from a file
void parse_resume(FILE* file, Resume* resume) {
    char line[1024];
    while (fgets(line, 1024, file) != NULL) {
        // Extract name
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(line + 5);
        }
        // Extract email
        if (strstr(line, "Email:") != NULL) {
            resume->email = strdup(line + 6);
        }
        // Extract phone
        if (strstr(line, "Phone:") != NULL) {
            resume->phone = strdup(line + 6);
        }
        // Extract summary
        if (strstr(line, "Summary:") != NULL) {
            resume->summary = strdup(line + 8);
        }
        // Extract education
        if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(line + 9);
        }
        // Extract experience
        if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(line + 10);
        }
        // Extract skills
        if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(line + 7);
        }
    }
}

// Function to print a resume
void print_resume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Summary: %s\n", resume->summary);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n", resume->skills);
}

int main() {
    // Open a file containing a resume
    FILE* file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Create a resume struct
    Resume resume;

    // Parse the resume from the file
    parse_resume(file, &resume);

    // Print the resume
    print_resume(&resume);

    // Close the file
    fclose(file);

    return 0;
}