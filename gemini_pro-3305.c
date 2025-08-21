//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: ephemeral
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
} resume;

// Function to parse a resume from a file
resume *parse_resume(char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Allocate memory for the resume
    resume *r = malloc(sizeof(resume));
    if (r == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        return NULL;
    }

    // Read the resume data from the file
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the name
        if (strstr(line, "Name:") != NULL) {
            r->name = strdup(line + 5);
        }

        // Parse the email
        if (strstr(line, "Email:") != NULL) {
            r->email = strdup(line + 6);
        }

        // Parse the phone number
        if (strstr(line, "Phone:") != NULL) {
            r->phone = strdup(line + 6);
        }

        // Parse the address
        if (strstr(line, "Address:") != NULL) {
            r->address = strdup(line + 8);
        }

        // Parse the skills
        if (strstr(line, "Skills:") != NULL) {
            r->skills = strdup(line + 7);
        }

        // Parse the education
        if (strstr(line, "Education:") != NULL) {
            r->education = strdup(line + 10);
        }

        // Parse the experience
        if (strstr(line, "Experience:") != NULL) {
            r->experience = strdup(line + 11);
        }
    }

    // Close the file
    fclose(fp);

    // Return the resume
    return r;
}

// Function to print a resume
void print_resume(resume *r)
{
  printf("Name: %s", r->name);
  printf("Email: %s", r->email);
  printf("Phone: %s", r->phone);
  printf("Address: %s", r->address);
  printf("Skills: %s", r->skills);
  printf("Education: %s", r->education);
  printf("Experience: %s", r->experience);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume from the file
    resume *r = parse_resume(argv[1]);
    if (r == NULL) {
        return 1;
    }

    // Print the resume
    print_resume(r);

    // Free the memory allocated for the resume
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->address);
    free(r->skills);
    free(r->education);
    free(r->experience);
    free(r);

    return 0;
}