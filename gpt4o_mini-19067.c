//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 1024

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[200];
    char education[200];
    char experience[400];
} Resume;

void parseResume(const char *resumeText, Resume *resume);
void displayResume(const Resume *resume);
void readResumesFromFile(const char *filename, Resume resumes[], int *count);

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    readResumesFromFile("resumes.txt", resumes, &resumeCount);

    printf("Parsed Resumes:\n");
    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
        printf("\n");
    }

    return 0;
}

void readResumesFromFile(const char *filename, Resume resumes[], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    char resumeText[MAX_LENGTH * 10]; // buffer for full resume text
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') {
            // Empty line indicates the end of a resume
            resumeText[strlen(resumeText)] = '\0'; // Ensure it's null-terminated
            parseResume(resumeText, &resumes[*count]);
            (*count)++;
            memset(resumeText, 0, sizeof(resumeText)); // Reset buffer
        } else {
            strncat(resumeText, line, sizeof(resumeText) - strlen(resumeText) - 1);
        }
    }

    // Parse the last resume if file didn't end with a newline
    if (strlen(resumeText) > 0) {
        parseResume(resumeText, &resumes[*count]);
        (*count)++;
    }

    fclose(file);
}

void parseResume(const char *resumeText, Resume *resume) {
    sscanf(resumeText, "Name: %49[^\n]\nEmail: %49[^\n]\nPhone: %14[^\n]\nSkills: %199[^\n]\nEducation: %199[^\n]\nExperience: %399[^\n]",
           resume->name, resume->email, resume->phone, resume->skills, resume->education, resume->experience);
}

void displayResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}