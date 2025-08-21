//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Resume data structure
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *summary;
    char *skills;
    char *experience;
    char *education;
} resume;

// Parse a resume file into a resume data structure
resume *parse_resume(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    // Allocate memory for the resume
    resume *r = malloc(sizeof(resume));

    // Read the name
    char line[1024];
    fgets(line, sizeof(line), file);
    r->name = strdup(line);

    // Read the email
    fgets(line, sizeof(line), file);
    r->email = strdup(line);

    // Read the phone
    fgets(line, sizeof(line), file);
    r->phone = strdup(line);

    // Read the summary
    fgets(line, sizeof(line), file);
    r->summary = strdup(line);

    // Read the skills
    fgets(line, sizeof(line), file);
    r->skills = strdup(line);

    // Read the experience
    fgets(line, sizeof(line), file);
    r->experience = strdup(line);

    // Read the education
    fgets(line, sizeof(line), file);
    r->education = strdup(line);

    // Close the file
    fclose(file);

    // Return the resume
    return r;
}

// Print a resume
void print_resume(resume *r) {
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);
    printf("Summary: %s\n", r->summary);
    printf("Skills: %s\n", r->skills);
    printf("Experience: %s\n", r->experience);
    printf("Education: %s\n", r->education);
}

// Free the memory allocated for a resume
void free_resume(resume *r) {
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->summary);
    free(r->skills);
    free(r->experience);
    free(r->education);
    free(r);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume file>\n", argv[0]);
        return 1;
    }

    // Parse the resume
    resume *r = parse_resume(argv[1]);
    if (!r) {
        fprintf(stderr, "Error: could not parse resume file\n");
        return 1;
    }

    // Print the resume
    print_resume(r);

    // Free the memory allocated for the resume
    free_resume(r);

    return 0;
}