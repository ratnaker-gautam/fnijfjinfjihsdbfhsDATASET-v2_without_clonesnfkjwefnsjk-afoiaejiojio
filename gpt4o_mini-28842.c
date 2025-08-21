//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skillCount;
} Resume;

// Function to parse the resume
Resume parseResume(const char *resumeText) {
    Resume parsedResume;
    parsedResume.skillCount = 0;

    // Sample parsing logic
    char *line = strtok(resumeText, "\n");
    while (line) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", parsedResume.name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", parsedResume.email);
        } else if (strstr(line, "Skills:")) {
            char *token = strtok(line + strlen("Skills: "), ", ");
            while (token != NULL && parsedResume.skillCount < MAX_SKILLS) {
                strcpy(parsedResume.skills[parsedResume.skillCount++], token);
                token = strtok(NULL, ", ");
            }
        }
        line = strtok(NULL, "\n");
    }
    
    return parsedResume;
}

// Function to display the parsed resume
void displayResume(Resume resume) {
    printf("=================================\n");
    printf("         Parsed Resume           \n");
    printf("=================================\n");
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Skills:\n");
    for (int i = 0; i < resume.skillCount; i++) {
        printf(" - %s\n", resume.skills[i]);
    }
    printf("=================================\n");
}

int main() {
    // A sample resume text to parse
    const char resumeText[] = 
        "Name: John Doe\n"
        "Email: john.doe@example.com\n"
        "Skills: C, C++, Data Structures, Problem Solving, Linux";

    printf("Welcome to the Curious Resume Parser!\n");
    printf("Let's dive into the text and extract some golden nuggets...\n");

    // Parsing the resume
    Resume myResume = parseResume(resumeText);

    // Displaying the results
    displayResume(myResume);

    printf("Parsing complete! Hope you enjoyed the journey!\n");
    return 0;
}