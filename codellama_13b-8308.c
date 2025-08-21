//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: happy
/*
 * C Resume Parsing System
 *
 * This program parses a resume and extracts the following information:
 * - Name
 * - Contact Information (email, phone number, address)
 * - Education
 * - Work Experience
 * - Skills
 * - Achievements
 * - Relevant Coursework
 *
 * The program is designed to be user-friendly and easy to use.
 * It can be run from the command line and takes the resume file as an argument.
 *
 * The program is written in C and uses the standard C library.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store information about a resume
typedef struct {
    char name[100];
    char email[50];
    char phone[50];
    char address[100];
    char education[100];
    char work_experience[100];
    char skills[100];
    char achievements[100];
    char coursework[100];
} Resume;

// Function to parse the resume file and extract information
void parse_resume(char* file_name, Resume* resume) {
    // Open the resume file
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    // Read the file line by line
    char line[100];
    while (fgets(line, 100, file) != NULL) {
        // Check for the name
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "%*s %s", resume->name);
        }

        // Check for the email
        if (strstr(line, "Email:") != NULL) {
            sscanf(line, "%*s %s", resume->email);
        }

        // Check for the phone number
        if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "%*s %s", resume->phone);
        }

        // Check for the address
        if (strstr(line, "Address:") != NULL) {
            sscanf(line, "%*s %s", resume->address);
        }

        // Check for education
        if (strstr(line, "Education:") != NULL) {
            sscanf(line, "%*s %s", resume->education);
        }

        // Check for work experience
        if (strstr(line, "Work Experience:") != NULL) {
            sscanf(line, "%*s %s", resume->work_experience);
        }

        // Check for skills
        if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "%*s %s", resume->skills);
        }

        // Check for achievements
        if (strstr(line, "Achievements:") != NULL) {
            sscanf(line, "%*s %s", resume->achievements);
        }

        // Check for relevant coursework
        if (strstr(line, "Relevant Coursework:") != NULL) {
            sscanf(line, "%*s %s", resume->coursework);
        }
    }

    // Close the file
    fclose(file);
}

// Function to display the parsed information
void display_resume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Work Experience: %s\n", resume->work_experience);
    printf("Skills: %s\n", resume->skills);
    printf("Achievements: %s\n", resume->achievements);
    printf("Relevant Coursework: %s\n", resume->coursework);
}

// Main function
int main(int argc, char* argv[]) {
    // Check for the resume file
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    // Create a resume structure
    Resume resume;

    // Parse the resume file
    parse_resume(argv[1], &resume);

    // Display the parsed information
    display_resume(&resume);

    return 0;
}