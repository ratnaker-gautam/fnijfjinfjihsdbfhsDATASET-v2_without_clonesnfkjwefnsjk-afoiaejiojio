//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store resume data
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *education;
    char *experience;
} resume_t;

// Function to parse a resume file
resume_t *parse_resume(char *filename) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Allocate memory for the resume struct
    resume_t *resume = malloc(sizeof(resume_t));
    if (resume == NULL) {
        perror("Error allocating memory");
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
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Check if the line contains the name
        if (strstr(line, "Name:")) {
            // Get the name from the line
            char *name = strdup(line + strlen("Name: "));
            resume->name = name;
        }

        // Check if the line contains the email
        else if (strstr(line, "Email:")) {
            // Get the email from the line
            char *email = strdup(line + strlen("Email: "));
            resume->email = email;
        }

        // Check if the line contains the phone
        else if (strstr(line, "Phone:")) {
            // Get the phone from the line
            char *phone = strdup(line + strlen("Phone: "));
            resume->phone = phone;
        }

        // Check if the line contains the address
        else if (strstr(line, "Address:")) {
            // Get the address from the line
            char *address = strdup(line + strlen("Address: "));
            resume->address = address;
        }

        // Check if the line contains the skills
        else if (strstr(line, "Skills:")) {
            // Get the skills from the line
            char *skills = strdup(line + strlen("Skills: "));
            resume->skills = skills;
        }

        // Check if the line contains the education
        else if (strstr(line, "Education:")) {
            // Get the education from the line
            char *education = strdup(line + strlen("Education: "));
            resume->education = education;
        }

        // Check if the line contains the experience
        else if (strstr(line, "Experience:")) {
            // Get the experience from the line
            char *experience = strdup(line + strlen("Experience: "));
            resume->experience = experience;
        }
    }

    // Close the resume file
    fclose(fp);

    // Return the resume struct
    return resume;
}

// Function to print a resume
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

    // Print the education
    printf("Education: %s\n", resume->education);

    // Print the experience
    printf("Experience: %s\n", resume->experience);
}

// Main function
int main(int argc, char **argv) {
    // Check if the user specified a resume file
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    // Parse the resume file
    resume_t *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the memory allocated for the resume struct
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->education);
    free(resume->experience);
    free(resume);

    return 0;
}