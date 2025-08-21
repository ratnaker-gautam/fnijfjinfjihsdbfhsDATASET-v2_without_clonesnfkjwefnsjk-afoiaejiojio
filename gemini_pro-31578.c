//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a Candidate struct to hold resume data
typedef struct Candidate {
    char name[50];
    char email[50];
    char phone[20];
    char skills[100];
    char experience[200];
    char education[100];
} Candidate;

// Function to parse a resume file and extract candidate data
Candidate parseResume(char *filename) {
    // Open the resume file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening resume file");
        exit(1);
    }

    // Define a Candidate struct to store the extracted data
    Candidate candidate;

    // Read the resume file line by line
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Parse the name
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %s", candidate.name);
        }

        // Parse the email
        else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %s", candidate.email);
        }

        // Parse the phone number
        else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %s", candidate.phone);
        }

        // Parse the skills
        else if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %s", candidate.skills);
        }

        // Parse the experience
        else if (strstr(line, "Experience:")) {
            sscanf(line, "Experience: %s", candidate.experience);
        }

        // Parse the education
        else if (strstr(line, "Education:")) {
            sscanf(line, "Education: %s", candidate.education);
        }
    }

    // Close the resume file
    fclose(file);

    // Return the parsed candidate data
    return candidate;
}

// Function to print the candidate data
void printCandidate(Candidate candidate) {
    printf("Name: %s\n", candidate.name);
    printf("Email: %s\n", candidate.email);
    printf("Phone: %s\n", candidate.phone);
    printf("Skills: %s\n", candidate.skills);
    printf("Experience: %s\n", candidate.experience);
    printf("Education: %s\n", candidate.education);
}

// Main function
int main() {
    // Define the resume file path
    char *filename = "resume.txt";

    // Parse the resume file
    Candidate candidate = parseResume(filename);

    // Print the candidate data
    printCandidate(candidate);

    return 0;
}