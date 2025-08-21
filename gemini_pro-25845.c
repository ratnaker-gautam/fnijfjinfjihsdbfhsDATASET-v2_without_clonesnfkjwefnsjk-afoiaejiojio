//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a resume
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *education;
    char *experience;
} resume_t;

// Parse a resume from a file
resume_t *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    // Allocate memory for the resume
    resume_t *resume = malloc(sizeof(resume_t));
    if (resume == NULL) {
        fclose(fp);
        return NULL;
    }

    // Parse the name
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->name = strdup(line);

    // Parse the email
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->email = strdup(line);

    // Parse the phone
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume->email);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->phone = strdup(line);

    // Parse the address
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume->email);
        free(resume->phone);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->address = strdup(line);

    // Parse the skills
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume->email);
        free(resume->phone);
        free(resume->address);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->skills = strdup(line);

    // Parse the education
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume->email);
        free(resume->phone);
        free(resume->address);
        free(resume->skills);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->education = strdup(line);

    // Parse the experience
    if (fgets(line, sizeof(line), fp) == NULL) {
        free(resume->name);
        free(resume->email);
        free(resume->phone);
        free(resume->address);
        free(resume->skills);
        free(resume->education);
        free(resume);
        fclose(fp);
        return NULL;
    }
    resume->experience = strdup(line);

    // Close the file
    fclose(fp);

    // Return the resume
    return resume;
}

// Print a resume
void print_resume(resume_t *resume) {
    printf("Name: %s", resume->name);
    printf("Email: %s", resume->email);
    printf("Phone: %s", resume->phone);
    printf("Address: %s", resume->address);
    printf("Skills: %s", resume->skills);
    printf("Education: %s", resume->education);
    printf("Experience: %s", resume->experience);
}

// Free a resume
void free_resume(resume_t *resume) {
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->address);
    free(resume->skills);
    free(resume->education);
    free(resume->experience);
    free(resume);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume
    char *filename = argv[1];
    resume_t *resume = parse_resume(filename);
    if (resume == NULL) {
        printf("Error parsing resume\n");
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the resume
    free_resume(resume);

    return 0;
}