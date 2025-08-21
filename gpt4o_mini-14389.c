//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[5][30]; // up to 5 skills
    int skillCount;
} Resume;

void parseLine(char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") != NULL) {
        char *token = strtok(line + 7, ", ");
        while (token != NULL && resume->skillCount < 5) {
            strcpy(resume->skills[resume->skillCount], token);
            resume->skillCount++;
            token = strtok(NULL, ", ");
        }
    }
}

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        parseLine(line, resume);
    }
    fclose(file);
}

void displayResume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills: ");
    for (int i = 0; i < resume->skillCount; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skillCount - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    parseResume(argv[1], &resumes[resumeCount]);
    resumeCount++;

    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}