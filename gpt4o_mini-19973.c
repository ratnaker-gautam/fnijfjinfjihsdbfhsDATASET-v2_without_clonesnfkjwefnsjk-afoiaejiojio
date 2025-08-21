//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parseResume(const char *filePath, Resume *resume) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[255];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Skills:")) {
            char *skill = strtok(line + 7, ", "); // Start after "Skills: "
            while (skill != NULL && resume->skill_count < MAX_SKILLS) {
                strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LENGTH);
                resume->skill_count++;
                skill = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void sortResumes(Resume resumes[], int count) {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if (strcmp(resumes[j].name, resumes[j + 1].name) > 0) {
                Resume temp = resumes[j];
                resumes[j] = resumes[j + 1];
                resumes[j + 1] = temp;
            }
        }
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    // Assuming resumes are stored in text files named resume1.txt, resume2.txt, etc.
    for (int i = 1; i <= MAX_RESUMES; i++) {
        char filePath[100];
        snprintf(filePath, sizeof(filePath), "resume%d.txt", i);
        parseResume(filePath, &resumes[resume_count]);
        resume_count++;
    }

    sortResumes(resumes, resume_count);

    printf("\nSorted Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printResume(&resumes[i]);
        printf("\n");
    }

    return 0;
}