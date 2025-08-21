//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUME_LENGTH 2048
#define MAX_SECTIONS 5

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[100];
    char work_experience[200];
    char skills[100];
} Resume;

void parse_line(char *line, Resume *resume) {
    char *token = strtok(line, ":");
    if (token == NULL) return;

    if (strcmp(token, "Name") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->name, token, sizeof(resume->name) - 1);
    }
    else if (strcmp(token, "Email") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->email, token, sizeof(resume->email) - 1);
    }
    else if (strcmp(token, "Phone") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->phone, token, sizeof(resume->phone) - 1);
    }
    else if (strcmp(token, "Education") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->education, token, sizeof(resume->education) - 1);
    }
    else if (strcmp(token, "Work Experience") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->work_experience, token, sizeof(resume->work_experience) - 1);
    }
    else if (strcmp(token, "Skills") == 0) {
        token = strtok(NULL, "\n");
        strncpy(resume->skills, token, sizeof(resume->skills) - 1);
    }
}

void display_resume(Resume *resume) {
    printf("Resume Details:\n");
    printf("=================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Work Experience: %s\n", resume->work_experience);
    printf("Skills: %s\n", resume->skills);
}

void read_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        parse_line(line, resume);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Resume resume = {0}; // Initialize all fields to zero
    read_resume(argv[1], &resume);
    display_resume(&resume);

    return 0;
}