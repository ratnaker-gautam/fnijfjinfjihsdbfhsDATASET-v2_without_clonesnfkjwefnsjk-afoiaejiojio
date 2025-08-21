//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

void clear_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
    resume->skill_count = 0;
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0;

        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%49[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%49[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%19[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *token = strtok(line + 7, ",");
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(token, "%29[^\n]", resume->skills[resume->skill_count]);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
        }
    }
    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file_1> [<resume_file_2> ... <resume_file_N>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    for (int i = 0; i < MAX_RESUMES; i++) {
        clear_resume(&resumes[i]);
    }

    int resume_count = 0;
    for (int i = 1; i < argc && resume_count < MAX_RESUMES; i++) {
        parse_resume(argv[i], &resumes[resume_count]);
        resume_count++;
    }

    for (int i = 0; i < resume_count; i++) {
        display_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}