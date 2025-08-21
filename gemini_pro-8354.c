//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the resume structure
struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
};

// Parse the resume from a file
struct resume *parse_resume(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    // Allocate memory for the resume
    struct resume *resume = malloc(sizeof(struct resume));
    if (resume == NULL) {
        printf("Error allocating memory for resume\n");
        fclose(file);
        return NULL;
    }

    // Read the resume data
    char buffer[1024];
    while (fgets(buffer, 1024, file) != NULL) {
        // Parse the name
        if (strstr(buffer, "Name:")) {
            resume->name = strdup(buffer + 6);
        }

        // Parse the email
        else if (strstr(buffer, "Email:")) {
            resume->email = strdup(buffer + 7);
        }

        // Parse the phone
        else if (strstr(buffer, "Phone:")) {
            resume->phone = strdup(buffer + 7);
        }

        // Parse the address
        else if (strstr(buffer, "Address:")) {
            resume->address = strdup(buffer + 9);
        }

        // Parse the skills
        else if (strstr(buffer, "Skills:")) {
            resume->skills = strdup(buffer + 8);
        }

        // Parse the experience
        else if (strstr(buffer, "Experience:")) {
            resume->experience = strdup(buffer + 12);
        }

        // Parse the education
        else if (strstr(buffer, "Education:")) {
            resume->education = strdup(buffer + 11);
        }
    }

    // Close the file
    fclose(file);

    // Return the resume
    return resume;
}

// Print the resume
void print_resume(struct resume *resume) {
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
void free_resume(struct resume *resume) {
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
int main(int argc, char *argv[]) {
    // Check if the user specified a file name
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume
    struct resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the memory allocated for the resume
    free_resume(resume);

    return 0;
}