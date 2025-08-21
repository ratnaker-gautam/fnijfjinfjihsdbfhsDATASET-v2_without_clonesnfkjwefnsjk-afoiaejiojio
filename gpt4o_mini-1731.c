//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 512

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
} Resume;

void initializeResume(Resume *resume) {
    strncpy(resume->name, "Not Provided", MAX_LENGTH);
    strncpy(resume->email, "Not Provided", MAX_LENGTH);
    strncpy(resume->phone, "Not Provided", MAX_LENGTH);
    strncpy(resume->skills, "Not Provided", MAX_LENGTH);
}

void parseResume(const char* filepath, Resume* resume) {
    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        printf("Could not open file %s for reading. Please check the file path.\n", filepath);
        return;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %[^\n]", resume->skills);
        }
    }

    fclose(file);
}

void displayResume(const Resume *resume) {
    printf("-------- Resume --------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("------------------------\n");
}

int main() {
    printf("Welcome to the Grateful Resume Parsing System!\n");
    printf("We appreciate your efforts in providing your resume.\n");

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    // You can replace these with actual file paths for demonstration
    const char *fileList[] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt"
    };
    
    for (int i = 0; i < sizeof(fileList)/sizeof(fileList[0]); i++) {
        printf("Parsing resume file: %s...\n", fileList[i]);
        initializeResume(&resumes[i]);
        parseResume(fileList[i], &resumes[i]);
        displayResume(&resumes[i]);
        resumeCount++;
    }

    printf("Thank you for using the Grateful Resume Parsing System!\n");
    printf("Parsed %d resumes successfully.\n", resumeCount);
    return 0;
}