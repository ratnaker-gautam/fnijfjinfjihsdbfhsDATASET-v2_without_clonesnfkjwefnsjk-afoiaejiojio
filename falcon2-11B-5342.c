//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Define structures for resume data
typedef struct {
    char name[100];
    char title[100];
    char company[100];
    char position[100];
    char location[100];
    char phone[20];
    char email[50];
    char website[100];
    char skills[100];
    char education[100];
    char experience[100];
} Resume;

// Function to parse resume data from a file
void parseResume(FILE* file, Resume* resume) {
    char line[1000];

    // Read each line of the file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Check if line is empty or comment
        if (line[0] == '\0' || line[0] == '#')
            continue;

        // Tokenize line into fields
        char* token = strtok(line, " \t");
        while (token!= NULL) {
            // Assign fields to resume data
            if (strcmp(token, "NAME") == 0)
                strcpy(resume->name, token + 5);
            else if (strcmp(token, "TITLE") == 0)
                strcpy(resume->title, token + 5);
            else if (strcmp(token, "COMPANY") == 0)
                strcpy(resume->company, token + 5);
            else if (strcmp(token, "POSITION") == 0)
                strcpy(resume->position, token + 5);
            else if (strcmp(token, "LOCATION") == 0)
                strcpy(resume->location, token + 5);
            else if (strcmp(token, "PHONE") == 0)
                strcpy(resume->phone, token + 5);
            else if (strcmp(token, "EMAIL") == 0)
                strcpy(resume->email, token + 5);
            else if (strcmp(token, "WEBSITE") == 0)
                strcpy(resume->website, token + 5);
            else if (strcmp(token, "SKILLS") == 0)
                strcpy(resume->skills, token + 5);
            else if (strcmp(token, "EDUCATION") == 0)
                strcpy(resume->education, token + 5);
            else if (strcmp(token, "EXPERIENCE") == 0)
                strcpy(resume->experience, token + 5);
            else
                printf("Invalid field: %s\n", token);

            token = strtok(NULL, " \t");
        }
    }
}

// Function to print resume data
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Title: %s\n", resume->title);
    printf("Company: %s\n", resume->company);
    printf("Position: %s\n", resume->position);
    printf("Location: %s\n", resume->location);
    printf("Phone: %s\n", resume->phone);
    printf("Email: %s\n", resume->email);
    printf("Website: %s\n", resume->website);
    printf("Skills: %s\n", resume->skills);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

// Function to main program
int main() {
    Resume resume;
    strcpy(resume.name, "John Doe");
    strcpy(resume.title, "Software Engineer");
    strcpy(resume.company, "ABC Corp");
    strcpy(resume.position, "Software Developer");
    strcpy(resume.location, "New York, NY");
    strcpy(resume.phone, "123-456-7890");
    strcpy(resume.email, "johndoe@example.com");
    strcpy(resume.website, "www.johndoe.com");
    strcpy(resume.skills, "C++, Java, Python");
    strcpy(resume.education, "Bachelor's in Computer Science");
    strcpy(resume.experience, "3 years");

    // Print initial resume data
    printf("Initial Resume:\n");
    printResume(&resume);

    // Parse resume data from file
    FILE* file = fopen("resume.txt", "r");
    parseResume(file, &resume);

    // Print updated resume data
    printf("Updated Resume:\n");
    printResume(&resume);

    // Close file
    fclose(file);

    return 0;
}