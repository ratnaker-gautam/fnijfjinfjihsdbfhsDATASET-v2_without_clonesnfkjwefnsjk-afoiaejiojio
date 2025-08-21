//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the resume data
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} resume;

// Function to parse a resume file
resume *parse_resume(char *filename) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    // Allocate memory for the resume struct
    resume *resume = malloc(sizeof(resume));
    if (!resume) {
        fclose(file);
        return NULL;
    }

    // Read the resume data
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Parse the name
        if (strstr(line, "Name: ")) {
            resume->name = strdup(line + 6);
        }
        // Parse the email
        else if (strstr(line, "Email: ")) {
            resume->email = strdup(line + 7);
        }
        // Parse the phone
        else if (strstr(line, "Phone: ")) {
            resume->phone = strdup(line + 7);
        }
        // Parse the skills
        else if (strstr(line, "Skills: ")) {
            resume->skills = strdup(line + 8);
        }
        // Parse the experience
        else if (strstr(line, "Experience: ")) {
            resume->experience = strdup(line + 12);
        }
        // Parse the education
        else if (strstr(line, "Education: ")) {
            resume->education = strdup(line + 11);
        }
    }

    // Close the resume file
    fclose(file);

    // Return the resume struct
    return resume;
}

// Function to print the resume data
void print_resume(resume *resume) {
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
}

// Main function
int main() {
    // Parse the resume file
    resume *resume = parse_resume("resume.txt");
    if (!resume) {
        printf("Error parsing resume file\n");
        return 1;
    }

    // Print the resume data
    print_resume(resume);

    // Free the resume struct
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return 0;
}