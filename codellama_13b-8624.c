//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <string.h>

// Structure to represent a resume
struct Resume {
    char name[20];
    char email[50];
    char phone[20];
    char skills[100];
    char experience[100];
    char education[100];
};

// Function to parse a resume from a file
void parseResume(char *filename, struct Resume *resume) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return;
    }

    // Read the file line by line
    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Check for the name
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->name);
        }
        // Check for the email
        else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->email);
        }
        // Check for the phone number
        else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->phone);
        }
        // Check for the skills
        else if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->skills);
        }
        // Check for the experience
        else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->experience);
        }
        // Check for the education
        else if (strstr(line, "Education:") != NULL) {
            sscanf(line, "%*[^:]: %s", resume->education);
        }
    }

    // Close the file
    fclose(fp);
}

// Function to print the parsed resume
void printResume(struct Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// Main function
int main() {
    // Define the resume structure
    struct Resume resume;

    // Parse the resume from a file
    parseResume("resume.txt", &resume);

    // Print the parsed resume
    printResume(&resume);

    return 0;
}