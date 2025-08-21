//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to store candidate information
typedef struct Candidate {
    char *name;
    char *email;
    char *phone;
    char *skills;
} Candidate;

// Function to parse a resume file and extract candidate information
Candidate *parse_resume(char *filename) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening resume file: %s\n", filename);
        return NULL;
    }

    // Allocate memory for the candidate structure
    Candidate *candidate = malloc(sizeof(Candidate));
    if (candidate == NULL) {
        printf("Error allocating memory for candidate structure\n");
        fclose(fp);
        return NULL;
    }

    // Initialize the candidate structure
    candidate->name = NULL;
    candidate->email = NULL;
    candidate->phone = NULL;
    candidate->skills = NULL;

    // Read the resume file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove leading and trailing whitespace
        strtok(line, " \t\n");

        // Check if the line contains the candidate's name
        if (strstr(line, "Name:") != NULL) {
            // Extract the candidate's name
            candidate->name = strdup(line + 6);
        }

        // Check if the line contains the candidate's email address
        else if (strstr(line, "Email:") != NULL) {
            // Extract the candidate's email address
            candidate->email = strdup(line + 7);
        }

        // Check if the line contains the candidate's phone number
        else if (strstr(line, "Phone:") != NULL) {
            // Extract the candidate's phone number
            candidate->phone = strdup(line + 7);
        }

        // Check if the line contains the candidate's skills
        else if (strstr(line, "Skills:") != NULL) {
            // Extract the candidate's skills
            candidate->skills = strdup(line + 8);
        }
    }

    // Close the resume file
    fclose(fp);

    // Return the candidate structure
    return candidate;
}

// Function to print the candidate information
void print_candidate(Candidate *candidate) {
    // Print the candidate's name
    printf("Name: %s\n", candidate->name);

    // Print the candidate's email address
    printf("Email: %s\n", candidate->email);

    // Print the candidate's phone number
    printf("Phone: %s\n", candidate->phone);

    // Print the candidate's skills
    printf("Skills: %s\n", candidate->skills);
}

// Main function
int main() {
    // Parse the resume file
    Candidate *candidate = parse_resume("resume.txt");

    // Check if the candidate was parsed successfully
    if (candidate == NULL) {
        printf("Error parsing resume file\n");
        return EXIT_FAILURE;
    }

    // Print the candidate information
    print_candidate(candidate);

    // Free the memory allocated for the candidate structure
    free(candidate->name);
    free(candidate->email);
    free(candidate->phone);
    free(candidate->skills);
    free(candidate);

    return EXIT_SUCCESS;
}