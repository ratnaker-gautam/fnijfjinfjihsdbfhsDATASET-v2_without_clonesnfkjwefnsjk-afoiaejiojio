//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the structure of a resume
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume_t;

// Define the function to parse a resume
bool parse_resume(resume_t *resume, FILE *fp) {
    char line[1024];
    bool in_section = false;
    char *section_name = NULL;

    // Read the resume line by line
    while (fgets(line, sizeof(line), fp)) {
        // Check if the line is empty or a comment
        if (strlen(line) == 0 || line[0] == '#') {
            continue;
        }

        // Check if the line is the start of a new section
        if (line[0] == '[') {
            // Get the section name
            section_name = strtok(line, "]");
            // Set the flag to indicate that we are in a section
            in_section = true;
            continue;
        }

        // Check if we are in a section
        if (in_section) {
            // Add the line to the appropriate section of the resume
            if (strcmp(section_name, "Name") == 0) {
                resume->name = strdup(line);
            } else if (strcmp(section_name, "Email") == 0) {
                resume->email = strdup(line);
            } else if (strcmp(section_name, "Phone") == 0) {
                resume->phone = strdup(line);
            } else if (strcmp(section_name, "Address") == 0) {
                resume->address = strdup(line);
            } else if (strcmp(section_name, "Skills") == 0) {
                resume->skills = strdup(line);
            } else if (strcmp(section_name, "Experience") == 0) {
                resume->experience = strdup(line);
            } else if (strcmp(section_name, "Education") == 0) {
                resume->education = strdup(line);
            }
        }

        // Check if the line is the end of a section
        if (line[0] == ']') {
            // Set the flag to indicate that we are not in a section
            in_section = false;
        }
    }

    // Return true if the resume was parsed successfully
    return true;
}

// Define the function to print a resume
void print_resume(resume_t *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a resume file
    if (argc != 2) {
        printf("Usage: %s resume.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the resume file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return EXIT_FAILURE;
    }

    // Parse the resume
    resume_t resume;
    if (!parse_resume(&resume, fp)) {
        fprintf(stderr, "Error parsing resume\n");
        return EXIT_FAILURE;
    }

    // Print the resume
    print_resume(&resume);

    // Free the memory allocated for the resume
    free(resume.name);
    free(resume.email);
    free(resume.phone);
    free(resume.address);
    free(resume.skills);
    free(resume.experience);
    free(resume.education);

    // Close the resume file
    fclose(fp);

    return EXIT_SUCCESS;
}