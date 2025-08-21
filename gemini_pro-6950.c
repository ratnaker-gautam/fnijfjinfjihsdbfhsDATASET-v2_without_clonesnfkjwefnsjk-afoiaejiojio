//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Data structures
typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
    char *awards;
} Resume;

// Function prototypes
Resume *parse_resume(char *filename);
void print_resume(Resume *resume);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the resume
    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        printf("Error parsing resume\n");
        return EXIT_FAILURE;
    }

    // Print the resume
    print_resume(resume);

    // Free the resume
    free(resume);

    return EXIT_SUCCESS;
}

// Parse a resume from a file
Resume *parse_resume(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    // Allocate memory for the resume
    Resume *resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        fclose(file);
        return NULL;
    }

    // Initialize the resume
    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->skills = NULL;
    resume->experience = NULL;
    resume->education = NULL;
    resume->awards = NULL;

    // Read the resume
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Get the line type
        char *type = strtok(line, ":");
        if (type == NULL) {
            continue;
        }

        // Get the line value
        char *value = strtok(NULL, "\n");
        if (value == NULL) {
            continue;
        }

        // Set the resume field
        if (strcmp(type, "Name") == 0) {
            resume->name = strdup(value);
        } else if (strcmp(type, "Email") == 0) {
            resume->email = strdup(value);
        } else if (strcmp(type, "Phone") == 0) {
            resume->phone = strdup(value);
        } else if (strcmp(type, "Skills") == 0) {
            resume->skills = strdup(value);
        } else if (strcmp(type, "Experience") == 0) {
            resume->experience = strdup(value);
        } else if (strcmp(type, "Education") == 0) {
            resume->education = strdup(value);
        } else if (strcmp(type, "Awards") == 0) {
            resume->awards = strdup(value);
        }
    }

    // Close the file
    fclose(file);

    // Return the resume
    return resume;
}

// Print a resume
void print_resume(Resume *resume) {
    // Print the name
    printf("Name: %s\n", resume->name);

    // Print the email
    printf("Email: %s\n", resume->email);

    // Print the phone
    printf("Phone: %s\n", resume->phone);

    // Print the skills
    printf("Skills: %s\n", resume->skills);

    // Print the experience
    printf("Experience: %s\n", resume->experience);

    // Print the education
    printf("Education: %s\n", resume->education);

    // Print the awards
    printf("Awards: %s\n", resume->awards);
}