//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parseResumeLine(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        strncpy(resume->name, line + 5, MAX_NAME_LENGTH);
        resume->name[strcspn(resume->name, "\n")] = 0;
    } else if (strncmp(line, "Email:", 6) == 0) {
        strncpy(resume->email, line + 6, MAX_EMAIL_LENGTH);
        resume->email[strcspn(resume->email, "\n")] = 0;
    } else if (strncmp(line, "Phone:", 6) == 0) {
        strncpy(resume->phone, line + 6, MAX_PHONE_LENGTH);
        resume->phone[strcspn(resume->phone, "\n")] = 0;
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ",");
        resume->skill_count = 0;
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count], token, MAX_SKILL_LENGTH);
            resume->skills[resume->skill_count][strcspn(resume->skills[resume->skill_count], "\n")] = 0;
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void printResume(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s%s", resume->skills[i], i < resume->skill_count - 1 ? ", " : "\n");
    }
}

void loadResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseResumeLine(line, resume);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    memset(&resume, 0, sizeof(Resume));
    
    loadResume(argv[1], &resume);
    printResume(&resume);

    return EXIT_SUCCESS;
}