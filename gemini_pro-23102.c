//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store resume data
typedef struct resume {
    char name[50];
    char email[50];
    char phone[20];
    char skills[100];
    char experience[1000];
    char education[500];
} resume;

// Function to parse a resume file
int parse_resume(const char *filename, resume *resume) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("fopen");
        return 1;
    }

    // Read the resume file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Parse the name
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %s", resume->name);
        }

        // Parse the email
        if (strstr(line, "Email:")) {
            sscanf(line, "Email: %s", resume->email);
        }

        // Parse the phone
        if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %s", resume->phone);
        }

        // Parse the skills
        if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %s", resume->skills);
        }

        // Parse the experience
        if (strstr(line, "Experience:")) {
            strcat(resume->experience, line);
        }

        // Parse the education
        if (strstr(line, "Education:")) {
            strcat(resume->education, line);
        }
    }

    // Close the resume file
    fclose(file);

    return 0;
}

// Function to print a resume
void print_resume(const resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Parse the resume file
    resume resume;
    if (parse_resume(argv[1], &resume)) {
        return 1;
    }

    // Print the resume
    print_resume(&resume);

    return 0;
}