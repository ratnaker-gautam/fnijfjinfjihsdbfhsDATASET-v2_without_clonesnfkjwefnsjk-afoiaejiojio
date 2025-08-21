//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
    char experience[MAX_LENGTH];
    char education[MAX_LENGTH];
} Resume;

void parseResume(const char* filename, Resume* resumes, int* count) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LENGTH];
    int resumeIndex = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resumes[resumeIndex].name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resumes[resumeIndex].email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resumes[resumeIndex].phone);
        } else if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %[^\n]", resumes[resumeIndex].skills);
        } else if (strstr(line, "Experience:")) {
            sscanf(line, "Experience: %[^\n]", resumes[resumeIndex].experience);
        } else if (strstr(line, "Education:")) {
            sscanf(line, "Education: %[^\n]", resumes[resumeIndex].education);
            resumeIndex++;
        }

        if (resumeIndex >= MAX_RESUMES) {
            printf("Warning: Reached maximum resumes limit\n");
            break;
        }
    }

    *count = resumeIndex;
    fclose(file);
}

void printResumes(Resume* resumes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: %s\n", resumes[i].skills);
        printf("Experience: %s\n", resumes[i].experience);
        printf("Education: %s\n", resumes[i].education);
        printf("\n---------------------------------------\n");
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    printf("Welcome to the Resume Parsing System!\n");
    printf("Please provide the filename of the resumes to parse: ");

    char filename[MAX_LENGTH];
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline character

    parseResume(filename, resumes, &resumeCount);
    printResumes(resumes, resumeCount);

    return 0;
}