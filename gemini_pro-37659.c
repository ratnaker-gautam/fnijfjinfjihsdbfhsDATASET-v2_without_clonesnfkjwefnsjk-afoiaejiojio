//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store resume data
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume;

// Function to parse a resume file
int parse_resume(char *filename, resume *resume) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening resume file: %s\n", filename);
        return 1;
    }

    // Read the resume file line by line and parse each line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Parse the line based on the first character
        switch (line[0]) {
            case 'N':
                // Name
                resume->name = strdup(line + 2);
                break;
            case 'E':
                // Email
                resume->email = strdup(line + 2);
                break;
            case 'P':
                // Phone
                resume->phone = strdup(line + 2);
                break;
            case 'A':
                // Address
                resume->address = strdup(line + 2);
                break;
            case 'S':
                // Skills
                resume->skills = strdup(line + 2);
                break;
            case 'X':
                // Experience
                resume->experience = strdup(line + 2);
                break;
            case 'D':
                // Education
                resume->education = strdup(line + 2);
                break;
        }
    }

    // Close the resume file
    fclose(file);

    return 0;
}

// Function to print a resume
void print_resume(resume *resume) {
    // Print the resume data
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if a resume file was specified
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
        return 1;
    }

    // Parse the resume file
    resume resume;
    int status = parse_resume(argv[1], &resume);
    if (status != 0) {
        return status;
    }

    // Print the resume data
    print_resume(&resume);

    // Free the memory allocated for the resume data
    free(resume.name);
    free(resume.email);
    free(resume.phone);
    free(resume.address);
    free(resume.skills);
    free(resume.experience);
    free(resume.education);

    return 0;
}