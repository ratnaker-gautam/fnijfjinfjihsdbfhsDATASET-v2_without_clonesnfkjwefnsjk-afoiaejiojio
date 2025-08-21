//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skill_count;
} Resume;

void parseLine(char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strstr(line, "Email:") == line) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strstr(line, "Phone:") == line) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") == line) {
        char *token = strtok(line + 7, ",");
        resume->skill_count = 0;
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, "%[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void printResume(const Resume *resume) {
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("\n");
}

int loadResumes(const char *filename, Resume resumes[], int max_resumes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 0;
    }

    char line[MAX_LENGTH];
    int resume_count = 0;
    Resume resume;

    while (fgets(line, MAX_LENGTH, file) && resume_count < max_resumes) {
        if (strlen(line) > 1) {
            parseLine(line, &resume);
        } else {
            // End of current resume, store it and reset
            resumes[resume_count++] = resume;
            memset(&resume, 0, sizeof(Resume)); // Reset the resume
        }
    }
    fclose(file);
    return resume_count;
}

int main() {
    Resume resumes[MAX_RESUMES];
    int count = loadResumes("resumes.txt", resumes, MAX_RESUMES);

    if (count > 0) {
        for (int i = 0; i < count; i++) {
            printResume(&resumes[i]);
        }
    } else {
        printf("No resumes found or failed to load.\n");
    }

    return 0;
}