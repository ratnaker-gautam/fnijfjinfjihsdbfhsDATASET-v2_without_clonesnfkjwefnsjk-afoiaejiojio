//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Resume data structure
typedef struct Resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} Resume;

// Parse a resume from a file
Resume *parse_resume(char *filename) {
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

    // Initialize the resume fields
    resume->name = NULL;
    resume->email = NULL;
    resume->phone = NULL;
    resume->address = NULL;
    resume->skills = NULL;
    resume->experience = NULL;
    resume->education = NULL;

    // Parse the resume file
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Parse the name
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(strtok(line, ":"));
        }

        // Parse the email
        if (strstr(line, "Email:") != NULL) {
            resume->email = strdup(strtok(line, ":"));
        }

        // Parse the phone
        if (strstr(line, "Phone:") != NULL) {
            resume->phone = strdup(strtok(line, ":"));
        }

        // Parse the address
        if (strstr(line, "Address:") != NULL) {
            resume->address = strdup(strtok(line, ":"));
        }

        // Parse the skills
        if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(strtok(line, ":"));
        }

        // Parse the experience
        if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(strtok(line, ":"));
        }

        // Parse the education
        if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(strtok(line, ":"));
        }
    }

    // Close the file
    fclose(file);

    // Return the resume
    return resume;
}

// Print a resume
void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// Free a resume
void free_resume(Resume *resume) {
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume
    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        printf("Error: Could not parse resume.\n");
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the resume
    free_resume(resume);

    return 0;
}