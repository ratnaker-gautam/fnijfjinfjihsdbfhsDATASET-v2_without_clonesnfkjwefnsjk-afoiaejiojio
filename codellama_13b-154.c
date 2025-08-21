//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: detailed
/*
 * C Resume Parsing System
 *
 * This program takes a resume as input and extracts the relevant information such as name,
 * contact information, education, experience, skills, and achievements.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure to store the resume data
struct resume {
    char name[100];
    char contact_info[100];
    char education[100];
    char experience[100];
    char skills[100];
    char achievements[100];
};

// Function to parse the resume data
void parse_resume(struct resume *resume, char *input) {
    // Initialize the structure with default values
    strcpy(resume->name, "");
    strcpy(resume->contact_info, "");
    strcpy(resume->education, "");
    strcpy(resume->experience, "");
    strcpy(resume->skills, "");
    strcpy(resume->achievements, "");

    // Split the input string into tokens
    char *token = strtok(input, " ");
    while (token != NULL) {
        // Check if the token matches any of the keywords
        if (strcmp(token, "name:") == 0) {
            // Get the name
            token = strtok(NULL, " ");
            strcpy(resume->name, token);
        } else if (strcmp(token, "contact:") == 0) {
            // Get the contact information
            token = strtok(NULL, " ");
            strcpy(resume->contact_info, token);
        } else if (strcmp(token, "education:") == 0) {
            // Get the education
            token = strtok(NULL, " ");
            strcpy(resume->education, token);
        } else if (strcmp(token, "experience:") == 0) {
            // Get the experience
            token = strtok(NULL, " ");
            strcpy(resume->experience, token);
        } else if (strcmp(token, "skills:") == 0) {
            // Get the skills
            token = strtok(NULL, " ");
            strcpy(resume->skills, token);
        } else if (strcmp(token, "achievements:") == 0) {
            // Get the achievements
            token = strtok(NULL, " ");
            strcpy(resume->achievements, token);
        }
        // Get the next token
        token = strtok(NULL, " ");
    }
}

int main() {
    // Declare the resume structure
    struct resume resume;

    // Get the resume input from the user
    char input[1000];
    printf("Enter the resume: ");
    fgets(input, 1000, stdin);

    // Parse the resume data
    parse_resume(&resume, input);

    // Print the resume data
    printf("Name: %s\n", resume.name);
    printf("Contact Information: %s\n", resume.contact_info);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    printf("Achievements: %s\n", resume.achievements);

    return 0;
}