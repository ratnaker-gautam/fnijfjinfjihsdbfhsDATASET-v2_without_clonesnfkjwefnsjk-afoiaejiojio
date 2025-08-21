//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 256
#define MAX_EMAIL_LENGTH 256
#define MAX_PHONE_LENGTH 20
#define MAX_SKILL_LENGTH 100
#define MAX_RESUMES 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[10][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skill:")) {
        if (resume->skill_count < 10) {
            sscanf(line, "Skill: %[^\n]", resume->skills[resume->skill_count++]);
        }
    }
}

void print_resume(const Resume *resume) {
    printf("-------------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("-------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    char line[MAX_LINE_LENGTH];
    int resume_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') {
            resume_count++;
            continue;
        }
        if (resume_count >= MAX_RESUMES) {
            fprintf(stderr, "Exceeded maximum number of resumes.\n");
            break;
        }
        parse_line(line, &resumes[resume_count]);
    }
    fclose(file);

    printf("Parsed Resumes:\n");
    for (int i = 0; i <= resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}