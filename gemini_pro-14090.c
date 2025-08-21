//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the resume struct
typedef struct resume {
    char* name;
    char* email;
    char* phone;
    char* skills;
    char* experience;
    char* education;
} resume;

// Declare the resume parser function
resume* parse_resume(char* filename) {
    // Open the resume file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open resume file '%s'.\n", filename);
        return NULL;
    }

    // Create a new resume struct
    resume* resume = malloc(sizeof(resume));
    if (resume == NULL) {
        printf("Error: Unable to allocate memory for resume struct.\n");
        fclose(file);
        return NULL;
    }

    // Parse the resume file
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Parse the name
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(line + 5);
        }

        // Parse the email
        else if (strstr(line, "Email:") != NULL) {
            resume->email = strdup(line + 6);
        }

        // Parse the phone number
        else if (strstr(line, "Phone:") != NULL) {
            resume->phone = strdup(line + 6);
        }

        // Parse the skills
        else if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(line + 7);
        }

        // Parse the experience
        else if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(line + 10);
        }

        // Parse the education
        else if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(line + 10);
        }
    }

    // Close the resume file
    fclose(file);

    // Return the resume struct
    return resume;
}

// Declare the main function
int main() {
    // Parse the resume file
    resume* resume = parse_resume("resume.txt");
    if (resume == NULL) {
        return 1;
    }

    // Print the resume
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);

    // Free the memory allocated for the resume struct
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return 0;
}