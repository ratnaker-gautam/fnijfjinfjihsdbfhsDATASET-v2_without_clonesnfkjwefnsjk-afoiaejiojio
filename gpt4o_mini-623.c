//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 1024
#define MAX_LINES 50
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[200];
    char experience[200];
} Resume;

void parseResume(const char *resumeText, Resume *resume) {
    char *lines[MAX_LINES];
    char *line = strtok(strdup(resumeText), "\n");
    int lineCount = 0;

    while (line != NULL && lineCount < MAX_LINES) {
        lines[lineCount++] = line;
        line = strtok(NULL, "\n");
    }

    for (int i = 0; i < lineCount; i++) {
        if (strncmp(lines[i], "Name:", 5) == 0) {
            sscanf(lines[i], "Name: %[^\n]", resume->name);
        } else if (strncmp(lines[i], "Email:", 6) == 0) {
            sscanf(lines[i], "Email: %[^\n]", resume->email);
        } else if (strncmp(lines[i], "Phone:", 6) == 0) {
            sscanf(lines[i], "Phone: %[^\n]", resume->phone);
        } else if (strncmp(lines[i], "Skills:", 7) == 0) {
            sscanf(lines[i], "Skills: %[^\n]", resume->skills);
        } else if (strncmp(lines[i], "Experience:", 11) == 0) {
            sscanf(lines[i], "Experience: %[^\n]", resume->experience);
        }
    }
}

void printParsedResume(const Resume *resume) {
    printf("=======================================\n");
    printf("Parsed Resume\n");
    printf("=======================================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("=======================================\n");
}

int main() {
    char sampleResume[MAX_RESUME_SIZE] =
        "Name: John Doe\n"
        "Email: john.doe@example.com\n"
        "Phone: (123) 456-7890\n"
        "Skills: C, C++, Python, Linux\n"
        "Experience: Software Developer at XYZ Corp.\n"
        "Responsible for developing applications.\n";

    Resume resume;
    memset(&resume, 0, sizeof(resume)); // Clear memory for the resume structure

    parseResume(sampleResume, &resume);
    printParsedResume(&resume);

    return 0;
}