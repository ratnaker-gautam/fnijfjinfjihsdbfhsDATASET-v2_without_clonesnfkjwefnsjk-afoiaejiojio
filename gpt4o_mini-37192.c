//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
    char experience[MAX_LENGTH * 5]; // Assume multiple jobs can be described
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        strcpy(resume->name, line + 5);
    } else if (strncmp(line, "Email:", 6) == 0) {
        strcpy(resume->email, line + 6);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        strcpy(resume->phone, line + 6);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        strcpy(resume->skills, line + 7);
    } else if (strncmp(line, "Experience:", 11) == 0) {
        strcat(resume->experience, line + 11);
        strcat(resume->experience, "\n"); // Newline for better formatting
    }
}

void shapeshift_resume(Resume *resume) {
    printf("=== Parsing Complete ===\n\n");
    printf("Name: %s", resume->name);
    printf("Email: %s", resume->email);
    printf("Phone: %s", resume->phone);
    printf("Skills: %s", resume->skills);
    printf("Experience:\n%s", resume->experience);
}

void reset_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    Resume resume;
    reset_resume(&resume);
    char line[MAX_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    fclose(file);
    
    shapeshift_resume(&resume);
    
    return EXIT_SUCCESS;
}