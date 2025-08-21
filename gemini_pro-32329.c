//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Declare the struct to store resume data
struct resume {
    char name[100];
    char email[100];
    char phone[100];
    char address[100];
    char skills[100];
    char experience[100];
    char education[100];
};

// Define the function to parse the resume
struct resume parse_resume(char *filename) {
    // Declare the resume struct
    struct resume resume;

    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening resume file\n");
        exit(1);
    }

    // Read the resume data
    char line[100];
    while (fgets(line, 100, file)) {
        // Parse the name
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %s", resume.name);
        }

        // Parse the email
        if (strstr(line, "Email:")) {
            sscanf(line, "Email: %s", resume.email);
        }

        // Parse the phone
        if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %s", resume.phone);
        }

        // Parse the address
        if (strstr(line, "Address:")) {
            sscanf(line, "Address: %s", resume.address);
        }

        // Parse the skills
        if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %s", resume.skills);
        }

        // Parse the experience
        if (strstr(line, "Experience:")) {
            sscanf(line, "Experience: %s", resume.experience);
        }

        // Parse the education
        if (strstr(line, "Education:")) {
            sscanf(line, "Education: %s", resume.education);
        }
    }

    // Close the resume file
    fclose(file);

    // Return the resume struct
    return resume;
}

// Define the main function
int main() {
    // Declare the filename
    char filename[] = "resume.txt";

    // Parse the resume
    struct resume resume = parse_resume(filename);

    // Print the resume data
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);

    return 0;
}