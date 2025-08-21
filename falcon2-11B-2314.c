//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to represent a resume
typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char address[100];
    char skills[100];
} Resume;

// Function to parse a resume
Resume* parseResume(char* resume) {
    Resume* resumePtr = NULL;

    // Allocate memory for a new resume
    resumePtr = (Resume*)malloc(sizeof(Resume));
    if (resumePtr == NULL) {
        printf("Error: Failed to allocate memory for a new resume.\n");
        return NULL;
    }

    // Parse the resume line by line
    char line[200];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Check if the line is empty
        if (strlen(line) == 0)
            continue;

        // Check if the line starts with 'Name:'
        if (strncmp(line, "Name:", 5) == 0) {
            // Extract name from the line
            char* nameEnd = strchr(line, ':');
            strncpy(resumePtr->name, line, nameEnd - line);
            resumePtr->name[nameEnd - line] = '\0';
            continue;
        }

        // Check if the line starts with 'Email:'
        if (strncmp(line, "Email:", 6) == 0) {
            // Extract email from the line
            char* emailEnd = strchr(line, ':');
            strncpy(resumePtr->email, line, emailEnd - line);
            resumePtr->email[emailEnd - line] = '\0';
            continue;
        }

        // Check if the line starts with 'Phone:'
        if (strncmp(line, "Phone:", 5) == 0) {
            // Extract phone from the line
            char* phoneEnd = strchr(line, ':');
            strncpy(resumePtr->phone, line, phoneEnd - line);
            resumePtr->phone[phoneEnd - line] = '\0';
            continue;
        }

        // Check if the line starts with 'Address:'
        if (strncmp(line, "Address:", 7) == 0) {
            // Extract address from the line
            char* addressEnd = strchr(line, ':');
            strncpy(resumePtr->address, line, addressEnd - line);
            resumePtr->address[addressEnd - line] = '\0';
            continue;
        }

        // Check if the line starts with 'Skills:'
        if (strncmp(line, "Skills:", 6) == 0) {
            // Extract skills from the line
            char* skillsEnd = strchr(line, ':');
            strncpy(resumePtr->skills, line, skillsEnd - line);
            resumePtr->skills[skillsEnd - line] = '\0';
            continue;
        }

        // If the line does not match any of the expected patterns, print an error message
        printf("Error: Invalid line format. Line: %s\n", line);
    }

    // If the resume parsing is successful, return the resume pointer
    return resumePtr;
}

int main() {
    char resume[100];
    printf("Enter a resume: ");
    fgets(resume, sizeof(resume), stdin);

    // Remove trailing newline character
    resume[strcspn(resume, "\n")] = '\0';

    Resume* resumePtr = parseResume(resume);
    if (resumePtr!= NULL) {
        printf("Resume parsed successfully.\n");
        printf("Name: %s\n", resumePtr->name);
        printf("Email: %s\n", resumePtr->email);
        printf("Phone: %s\n", resumePtr->phone);
        printf("Address: %s\n", resumePtr->address);
        printf("Skills: %s\n", resumePtr->skills);

        // Free memory allocated for the resume
        free(resumePtr);
    } else {
        printf("Error: Failed to parse the resume.\n");
    }

    return 0;
}