//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
/*
* C Resume Parsing System
* Dynamic style
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store resume data
struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[50];
    char skills[50];
    char experience[50];
    char education[50];
};

// Function to parse resume data from a string
void parse_resume(char *resume_string, struct Resume *resume) {
    // Split the string into individual fields
    char *name = strtok(resume_string, ",");
    char *email = strtok(NULL, ",");
    char *phone = strtok(NULL, ",");
    char *address = strtok(NULL, ",");
    char *skills = strtok(NULL, ",");
    char *experience = strtok(NULL, ",");
    char *education = strtok(NULL, ",");

    // Assign the fields to the resume structure
    strcpy(resume->name, name);
    strcpy(resume->email, email);
    strcpy(resume->phone, phone);
    strcpy(resume->address, address);
    strcpy(resume->skills, skills);
    strcpy(resume->experience, experience);
    strcpy(resume->education, education);
}

// Function to print resume data
void print_resume(struct Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
}

int main() {
    // Example resume string
    char resume_string[500] = "John Doe, johndoe@example.com, 555-555-5555, 123 Main St, Java, Python, 5 years, BS in Computer Science";

    // Create a resume structure
    struct Resume resume;

    // Parse the resume string
    parse_resume(resume_string, &resume);

    // Print the resume data
    print_resume(resume);

    return 0;
}