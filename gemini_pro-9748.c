//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Structure to store resume data
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *education;
    char *experience;
} resume;

// Function to parse a resume file
resume *parse_resume(char *filename) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return NULL;
    }

    // Create a new resume struct
    resume *r = malloc(sizeof(resume));
    if (r == NULL) {
        perror("Error allocating memory for resume");
        fclose(fp);
        return NULL;
    }

    // Initialize the resume struct
    r->name = NULL;
    r->email = NULL;
    r->phone = NULL;
    r->address = NULL;
    r->skills = NULL;
    r->education = NULL;
    r->experience = NULL;

    // Read the resume file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Check if the line contains the name
        if (strstr(line, "Name:") != NULL) {
            // Extract the name from the line
            r->name = strdup(line + 5);
        }

        // Check if the line contains the email
        else if (strstr(line, "Email:") != NULL) {
            // Extract the email from the line
            r->email = strdup(line + 6);
        }

        // Check if the line contains the phone
        else if (strstr(line, "Phone:") != NULL) {
            // Extract the phone from the line
            r->phone = strdup(line + 6);
        }

        // Check if the line contains the address
        else if (strstr(line, "Address:") != NULL) {
            // Extract the address from the line
            r->address = strdup(line + 8);
        }

        // Check if the line contains the skills
        else if (strstr(line, "Skills:") != NULL) {
            // Extract the skills from the line
            r->skills = strdup(line + 7);
        }

        // Check if the line contains the education
        else if (strstr(line, "Education:") != NULL) {
            // Extract the education from the line
            r->education = strdup(line + 10);
        }

        // Check if the line contains the experience
        else if (strstr(line, "Experience:") != NULL) {
            // Extract the experience from the line
            r->experience = strdup(line + 11);
        }
    }

    // Close the resume file
    fclose(fp);

    // Return the resume struct
    return r;
}

// Function to print a resume
void print_resume(resume *r) {
    // Print the name
    printf("Name: %s\n", r->name);

    // Print the email
    printf("Email: %s\n", r->email);

    // Print the phone
    printf("Phone: %s\n", r->phone);

    // Print the address
    printf("Address: %s\n", r->address);

    // Print the skills
    printf("Skills: %s\n", r->skills);

    // Print the education
    printf("Education: %s\n", r->education);

    // Print the experience
    printf("Experience: %s\n", r->experience);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified a resume file
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the resume file
    resume *r = parse_resume(argv[1]);
    if (r == NULL) {
        return EXIT_FAILURE;
    }

    // Print the resume
    print_resume(r);

    // Free the memory allocated for the resume struct
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->address);
    free(r->skills);
    free(r->education);
    free(r->experience);
    free(r);

    return EXIT_SUCCESS;
}