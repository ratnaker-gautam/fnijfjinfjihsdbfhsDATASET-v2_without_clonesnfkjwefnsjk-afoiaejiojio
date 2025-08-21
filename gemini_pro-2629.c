//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store resume data
typedef struct {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} Resume;

// Function to parse a resume from a text file
Resume *parse_resume(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Allocate memory for the resume
    Resume *resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        perror("Error allocating memory for resume");
        fclose(file);
        return NULL;
    }

    // Initialize the resume fields
    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->address = NULL;
    resume->skills = NULL;
    resume->experience = NULL;
    resume->education = NULL;

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Parse the line and extract the resume data
        if (strstr(line, "Name: ")) {
            resume->name = strdup(line + 6);
        } else if (strstr(line, "Email: ")) {
            resume->email = strdup(line + 7);
        } else if (strstr(line, "Phone: ")) {
            resume->phone = strdup(line + 7);
        } else if (strstr(line, "Address: ")) {
            resume->address = strdup(line + 9);
        } else if (strstr(line, "Skills: ")) {
            resume->skills = strdup(line + 8);
        } else if (strstr(line, "Experience: ")) {
            resume->experience = strdup(line + 12);
        } else if (strstr(line, "Education: ")) {
            resume->education = strdup(line + 11);
        }
    }

    // Close the file
    fclose(file);

    // Return the resume
    return resume;
}

// Function to print a resume
void print_resume(Resume *resume) {
    // Print the resume fields
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// Main function
int main(int argc, char **argv) {
    // Check if a filename was specified
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume
    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the memory allocated for the resume
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return 0;
}