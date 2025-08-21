//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void initResume(Resume *resume) {
    resume->skill_count = 0;
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int parseResume(const char *filePath, Resume *resume) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *skill = strtok(line + 7, ",");
            while (skill && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count++], skill);
                skill = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
    return 0;
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;
    
    const char *resumeFiles[] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt"
    };
    size_t numFiles = sizeof(resumeFiles) / sizeof(resumeFiles[0]);

    for (size_t i = 0; i < numFiles; i++) {
        if (resume_count >= MAX_RESUMES) break;
        
        initResume(&resumes[resume_count]);
        if (parseResume(resumeFiles[i], &resumes[resume_count]) == 0) {
            resume_count++;
        }
    }

    printf("Parsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("\n--- Resume %d ---\n", i + 1);
        printResume(&resumes[i]);
    }

    return 0;
}