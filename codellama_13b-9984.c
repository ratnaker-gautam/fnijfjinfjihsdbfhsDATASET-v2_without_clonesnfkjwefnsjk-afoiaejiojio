//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
/*
 * Resume Parsing System
 * Shape Shifting Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure to represent a resume
struct Resume {
    char *name;
    char *email;
    char *phone;
    char *education;
    char *experience;
    char *skills;
};

// Function to parse a resume from a file
void parseResume(char *filePath, struct Resume *resume) {
    // Open the file
    FILE *fp = fopen(filePath, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filePath);
        return;
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Check if the line contains the name
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(line + 5);
            continue;
        }

        // Check if the line contains the email
        if (strstr(line, "Email:") != NULL) {
            resume->email = strdup(line + 6);
            continue;
        }

        // Check if the line contains the phone number
        if (strstr(line, "Phone:") != NULL) {
            resume->phone = strdup(line + 6);
            continue;
        }

        // Check if the line contains the education
        if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(line + 9);
            continue;
        }

        // Check if the line contains the experience
        if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(line + 10);
            continue;
        }

        // Check if the line contains the skills
        if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(line + 6);
            continue;
        }
    }

    // Close the file
    fclose(fp);
}

// Function to display the resume
void displayResume(struct Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n", resume->skills);
}

int main() {
    // Create a new resume
    struct Resume resume;
    resume.name = NULL;
    resume.email = NULL;
    resume.phone = NULL;
    resume.education = NULL;
    resume.experience = NULL;
    resume.skills = NULL;

    // Parse the resume from a file
    parseResume("resume.txt", &resume);

    // Display the resume
    displayResume(&resume);

    return 0;
}