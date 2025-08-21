//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the resume structure
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *education;
    char *experience;
    char *skills;
} resume_t;

// Define the parser function
resume_t *parse_resume(char *filename) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    // Allocate memory for the resume
    resume_t *resume = malloc(sizeof(resume_t));
    if (!resume) {
        printf("Error allocating memory for resume\n");
        fclose(file);
        return NULL;
    }

    // Initialize the resume fields
    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->education = NULL;
    resume->experience = NULL;
    resume->skills = NULL;

    // Parse the resume file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Check if the line contains the name
        if (strstr(line, "Name:")) {
            // Extract the name from the line
            char *name = strstr(line, ":") + 1;
            resume->name = strdup(name);
        }

        // Check if the line contains the email
        if (strstr(line, "Email:")) {
            // Extract the email from the line
            char *email = strstr(line, ":") + 1;
            resume->email = strdup(email);
        }

        // Check if the line contains the phone
        if (strstr(line, "Phone:")) {
            // Extract the phone from the line
            char *phone = strstr(line, ":") + 1;
            resume->phone = strdup(phone);
        }

        // Check if the line contains the education
        if (strstr(line, "Education:")) {
            // Extract the education from the line
            char *education = strstr(line, ":") + 1;
            resume->education = strdup(education);
        }

        // Check if the line contains the experience
        if (strstr(line, "Experience:")) {
            // Extract the experience from the line
            char *experience = strstr(line, ":") + 1;
            resume->experience = strdup(experience);
        }

        // Check if the line contains the skills
        if (strstr(line, "Skills:")) {
            // Extract the skills from the line
            char *skills = strstr(line, ":") + 1;
            resume->skills = strdup(skills);
        }
    }

    // Close the resume file
    fclose(file);

    // Return the resume
    return resume;
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a resume file name
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    // Parse the resume file
    resume_t *resume = parse_resume(argv[1]);
    if (!resume) {
        printf("Error parsing resume file\n");
        return 1;
    }

    // Print the resume
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n", resume->skills);

    // Free the memory allocated for the resume
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->education);
    free(resume->experience);
    free(resume->skills);
    free(resume);

    // Return 0 to indicate success
    return 0;
}