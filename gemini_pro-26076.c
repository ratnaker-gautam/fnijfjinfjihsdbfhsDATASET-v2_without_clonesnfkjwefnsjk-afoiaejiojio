//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to store resume data
typedef struct resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char skills[200];
    char education[200];
    char experience[200];
} resume;

// Function to parse a resume file
resume parse_resume(char *filename) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        exit(1);
    }

    // Create a resume struct to store the data
    resume r;

    // Read the resume file line by line
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        // Parse the line and extract the data
        if (strstr(line, "Name: ")) {
            sscanf(line, "Name: %s", r.name);
        } else if (strstr(line, "Email: ")) {
            sscanf(line, "Email: %s", r.email);
        } else if (strstr(line, "Phone: ")) {
            sscanf(line, "Phone: %s", r.phone);
        } else if (strstr(line, "Address: ")) {
            sscanf(line, "Address: %s", r.address);
        } else if (strstr(line, "Skills: ")) {
            sscanf(line, "Skills: %s", r.skills);
        } else if (strstr(line, "Education: ")) {
            sscanf(line, "Education: %s", r.education);
        } else if (strstr(line, "Experience: ")) {
            sscanf(line, "Experience: %s", r.experience);
        }
    }

    // Close the resume file
    fclose(fp);

    // Return the resume struct
    return r;
}

// Function to print a resume
void print_resume(resume r) {
    // Print the resume data
    printf("Name: %s\n", r.name);
    printf("Email: %s\n", r.email);
    printf("Phone: %s\n", r.phone);
    printf("Address: %s\n", r.address);
    printf("Skills: %s\n", r.skills);
    printf("Education: %s\n", r.education);
    printf("Experience: %s\n", r.experience);
}

// Main function
int main() {
    // Parse the resume file
    resume r = parse_resume("resume.txt");

    // Print the resume
    print_resume(r);

    return 0;
}