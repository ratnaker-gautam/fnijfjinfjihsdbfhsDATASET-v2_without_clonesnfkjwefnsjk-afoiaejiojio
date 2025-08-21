//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[100];
    char skills[100];
} Resume;

void parseResume(const char *filename, Resume *resumes, int *resumeCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    Resume newResume;
    memset(&newResume, 0, sizeof(Resume)); // Clear the resume data
    int lineCount = 0;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; // Remove the newline character
        if (line[0] == '\0') {
            // Skip empty lines
            continue;
        }
        
        lineCount++;
        
        if (lineCount == 1) strcpy(newResume.name, line);          // First line - Name
        else if (lineCount == 2) strcpy(newResume.email, line);       // Second line - Email
        else if (lineCount == 3) strcpy(newResume.phone, line);       // Third line - Phone
        else if (lineCount == 4) strcpy(newResume.education, line);   // Fourth line - Education
        else if (lineCount == 5) strcpy(newResume.skills, line);       // Fifth line - Skills
        else if (lineCount >= 6) {
            // Resume ends here; we stop reading
            break;
        }
    }
    fclose(file);

    if (lineCount >= 5) {
        resumes[*resumeCount] = newResume;
        (*resumeCount)++;
        printf("Resume parsed successfully from '%s'!\n", filename);
    } else {
        printf("Not enough information in '%s'.\n", filename);
    }
}

void displayResumes(const Resume *resumes, int resumeCount) {
    for (int i = 0; i < resumeCount; i++) {
        printf("\n--- Resume %d ---\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Education: %s\n", resumes[i].education);
        printf("Skills: %s\n", resumes[i].skills);
        printf("--------------------\n");
    }
}

int main() {
    printf("Welcome to the Resume Parsing System! 🚀\n");

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    parseResume("resume1.txt", resumes, &resumeCount);
    parseResume("resume2.txt", resumes, &resumeCount);
    parseResume("resume3.txt", resumes, &resumeCount);

    printf("\nAll Resumes Parsed:\n");
    displayResumes(resumes, resumeCount);

    printf("Thank you for using the Resume Parsing System! 🎉\n");
    return 0;
}