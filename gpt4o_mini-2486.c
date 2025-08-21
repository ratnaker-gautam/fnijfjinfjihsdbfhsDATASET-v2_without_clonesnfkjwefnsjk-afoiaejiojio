//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SECTIONS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[5][30]; // Up to 5 skills
    int skill_count;
} Resume;

void init_resume(Resume *resume) {
    strcpy(resume->name, "N/A");
    strcpy(resume->email, "N/A");
    strcpy(resume->phone, "N/A");
    resume->skill_count = 0;
}

void parse_line(const char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char skills[200];
        sscanf(line + 7, "%[^\n]", skills);
        char *token = strtok(skills, ",");
        while (token != NULL && resume->skill_count < 5) {
            sscanf(token, "%s", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

void parse_resume_file(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open resume file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, resume);
    }

    fclose(file);
}

void prompt_user() {
    printf("Please enter the filename of the resume to parse: ");
}

int main(int argc, char *argv[]) {
    Resume resume;
    init_resume(&resume);

    if (argc < 2) {
        prompt_user();
        char filename[100];
        scanf("%s", filename);
        parse_resume_file(filename, &resume);
    } else {
        parse_resume_file(argv[1], &resume);
    }

    print_resume(&resume);

    return 0;
}