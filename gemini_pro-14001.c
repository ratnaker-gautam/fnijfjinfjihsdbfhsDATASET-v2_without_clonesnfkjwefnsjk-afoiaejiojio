//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>
#include <stdbool.h>

// Define a structure to represent a resume
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *education;
    char *experience;
} resume_t;

// Define a function to parse a resume file
resume_t *parse_resume(char *filename) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return NULL;
    }

    // Allocate memory for the resume struct
    resume_t *resume = malloc(sizeof(resume_t));
    if (resume == NULL) {
        perror("Error allocating memory for resume struct");
        fclose(fp);
        return NULL;
    }

    // Initialize the resume struct
    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->address = NULL;
    resume->skills = NULL;
    resume->education = NULL;
    resume->experience = NULL;

    // Read the resume file line by line
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Parse the line for the name
        if (strncmp(buffer, "Name:", 5) == 0) {
            resume->name = strdup(buffer + 5);
        }

        // Parse the line for the email
        else if (strncmp(buffer, "Email:", 6) == 0) {
            resume->email = strdup(buffer + 6);
        }

        // Parse the line for the phone
        else if (strncmp(buffer, "Phone:", 6) == 0) {
            resume->phone = strdup(buffer + 6);
        }

        // Parse the line for the address
        else if (strncmp(buffer, "Address:", 8) == 0) {
            resume->address = strdup(buffer + 8);
        }

        // Parse the line for the skills
        else if (strncmp(buffer, "Skills:", 7) == 0) {
            resume->skills = strdup(buffer + 7);
        }

        // Parse the line for the education
        else if (strncmp(buffer, "Education:", 10) == 0) {
            resume->education = strdup(buffer + 10);
        }

        // Parse the line for the experience
        else if (strncmp(buffer, "Experience:", 11) == 0) {
            resume->experience = strdup(buffer + 11);
        }
    }

    // Close the resume file
    fclose(fp);

    // Return the resume struct
    return resume;
}

// Define a function to print a resume
void print_resume(resume_t *resume) {
    // Print the resume header
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);

    // Print the resume body
    printf("Skills: %s\n", resume->skills);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

// Define a function to free the memory allocated to a resume
void free_resume(resume_t *resume) {
    // Free the name
    free(resume->name);

    // Free the email
    free(resume->email);

    // Free the phone
    free(resume->phone);

    // Free the address
    free(resume->address);

    // Free the skills
    free(resume->skills);

    // Free the education
    free(resume->education);

    // Free the experience
    free(resume->experience);

    // Free the resume struct
    free(resume);
}

// The main function
int main(int argc, char **argv) {
    // Check if the user has specified a resume file
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the resume file
    resume_t *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return EXIT_FAILURE;
    }

    // Print the resume
    print_resume(resume);

    // Free the memory allocated to the resume
    free_resume(resume);

    return EXIT_SUCCESS;
}