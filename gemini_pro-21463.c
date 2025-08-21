//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} resume;

int main() {
    resume r;
    char *buffer = NULL;
    size_t bufsize = 0;

    // Get the resume from the user.
    printf("Enter your resume:\n");
    getline(&buffer, &bufsize, stdin);

    // Parse the resume.
    char *name = strtok(buffer, "\n");
    char *email = strtok(NULL, "\n");
    char *phone = strtok(NULL, "\n");
    char *skills = strtok(NULL, "\n");
    char *experience = strtok(NULL, "\n");
    char *education = strtok(NULL, "\n");

    // Store the resume in the struct.
    r.name = name;
    r.email = email;
    r.phone = phone;
    r.skills = skills;
    r.experience = experience;
    r.education = education;

    // Print the resume.
    printf("Name: %s\n", r.name);
    printf("Email: %s\n", r.email);
    printf("Phone: %s\n", r.phone);
    printf("Skills: %s\n", r.skills);
    printf("Experience: %s\n", r.experience);
    printf("Education: %s\n", r.education);

    // Free the buffer.
    free(buffer);

    return 0;
}