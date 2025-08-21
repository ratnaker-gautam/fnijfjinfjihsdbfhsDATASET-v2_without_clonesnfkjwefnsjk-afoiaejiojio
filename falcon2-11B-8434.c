//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to parse the resume and extract relevant information
void parseResume(char* resume) {
    // Initialize variables
    char name[100];
    char contact[100];
    char skills[100][50];
    int numSkills = 0;
    int numExp = 0;

    // Read the resume line by line
    while (fgets(resume, 100, stdin)!= NULL) {
        // Remove newline character
        resume[strcspn(resume, "\n")] = '\0';

        // Check if the line is a name
        if (strstr(resume, "Name:")!= NULL) {
            sscanf(resume, "Name: %[^\n]", name);
        }

        // Check if the line is a contact
        if (strstr(resume, "Contact:")!= NULL) {
            sscanf(resume, "Contact: %[^\n]", contact);
        }

        // Check if the line is a skill
        if (strstr(resume, "Skill:")!= NULL) {
            sscanf(resume, "Skill: %s", skills[numSkills]);
            numSkills++;
        }

        // Check if the line is an experience
        if (strstr(resume, "Experience:")!= NULL) {
            sscanf(resume, "Experience: %[^\n]", resume);
            numExp++;
        }
    }

    // Output the parsed information
    printf("Name: %s\n", name);
    printf("Contact: %s\n", contact);
    printf("Skills:\n");
    for (int i = 0; i < numSkills; i++) {
        printf("%s\n", skills[i]);
    }
    printf("Experience:\n");
    for (int i = 0; i < numExp; i++) {
        printf("%s\n", resume);
    }
}

int main() {
    // Read the resume from user input
    char resume[100];
    printf("Enter your resume: ");
    fgets(resume, 100, stdin);

    // Parse the resume
    parseResume(resume);

    return 0;
}