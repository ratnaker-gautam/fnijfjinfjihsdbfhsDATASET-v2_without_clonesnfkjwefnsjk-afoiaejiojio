//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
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
    int skillCount;
} Resume;

void initializeResume(Resume *resume) {
    strcpy(resume->name, "Not Provided");
    strcpy(resume->email, "Not Provided");
    strcpy(resume->phone, "Not Provided");
    resume->skillCount = 0;
}

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        // Trim newline
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "Name: ", 6) == 0) {
            strcpy(resume->name, line + 6);
        } else if (strncmp(line, "Email: ", 7) == 0) {
            strcpy(resume->email, line + 7);
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            strcpy(resume->phone, line + 7);
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            char *token = strtok(line + 8, ", ");
            while (token != NULL && resume->skillCount < MAX_SKILLS) {
                strcpy(resume->skills[resume->skillCount], token);
                resume->skillCount++;
                token = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

void displayResume(const Resume *resume) {
    printf("\n--- Parsed Resume ---\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skillCount; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("---------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file.txt>\n", argv[0]);
        return 1;
    }

    Resume resume;
    initializeResume(&resume);
    parseResume(argv[1], &resume);
    displayResume(&resume);

    return 0;
}