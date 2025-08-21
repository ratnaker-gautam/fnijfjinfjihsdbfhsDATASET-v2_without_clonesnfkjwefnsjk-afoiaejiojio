//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the resume structure
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume_t;

// Parse the resume from a file
resume_t *parse_resume(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    // Allocate memory for the resume
    resume_t *resume = malloc(sizeof(resume_t));
    if (resume == NULL) {
        fclose(file);
        return NULL;
    }

    // Parse the name
    char *line = NULL;
    size_t len = 0;
    if (getline(&line, &len, file) != -1) {
        resume->name = strdup(line);
    }

    // Parse the email
    if (getline(&line, &len, file) != -1) {
        resume->email = strdup(line);
    }

    // Parse the phone
    if (getline(&line, &len, file) != -1) {
        resume->phone = strdup(line);
    }

    // Parse the address
    if (getline(&line, &len, file) != -1) {
        resume->address = strdup(line);
    }

    // Parse the skills
    if (getline(&line, &len, file) != -1) {
        resume->skills = strdup(line);
    }

    // Parse the experience
    if (getline(&line, &len, file) != -1) {
        resume->experience = strdup(line);
    }

    // Parse the education
    if (getline(&line, &len, file) != -1) {
        resume->education = strdup(line);
    }

    // Close the file
    fclose(file);

    // Return the resume
    return resume;
}

// Print the resume
void print_resume(resume_t *resume) {
    // Print the name
    printf("Name: %s\n", resume->name);

    // Print the email
    printf("Email: %s\n", resume->email);

    // Print the phone
    printf("Phone: %s\n", resume->phone);

    // Print the address
    printf("Address: %s\n", resume->address);

    // Print the skills
    printf("Skills: %s\n", resume->skills);

    // Print the experience
    printf("Experience: %s\n", resume->experience);

    // Print the education
    printf("Education: %s\n", resume->education);
}

// Free the memory allocated for the resume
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

    // Free the experience
    free(resume->experience);

    // Free the education
    free(resume->education);

    // Free the resume
    free(resume);
}

// Main function
int main() {
    // Parse the resume
    resume_t *resume = parse_resume("resume.txt");

    // Print the resume
    print_resume(resume);

    // Free the memory allocated for the resume
    free_resume(resume);

    return 0;
}