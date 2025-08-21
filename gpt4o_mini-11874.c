//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_RESUME_LENGTH 2048

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

// Function declarations
void init_resume(Resume *r);
void parse_line(char *line, Resume *r);
void extract_skills(char *line, Resume *r);
void print_resume(const Resume *r);

int main() {
    char resume_text[MAX_RESUME_LENGTH];
    Resume my_resume;
    FILE *file;

    init_resume(&my_resume);

    // Open the file for reading the resume (assumed to be 'resume.txt')
    file = fopen("resume.txt", "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open the resume file.\n");
        return 1;
    }

    // Read the resume line by line
    while (fgets(resume_text, sizeof(resume_text), file) != NULL) {
        parse_line(resume_text, &my_resume);
    }
    fclose(file);

    // Print the parsed resume
    print_resume(&my_resume);
    
    return 0;
}

void init_resume(Resume *r) {
    memset(r, 0, sizeof(Resume));
}

void parse_line(char *line, Resume *r) {
    // Remove newline character
    line[strcspn(line, "\n")] = 0;

    // Check for name
    if (strncmp(line, "Name:", 5) == 0) {
        strcpy(r->name, line + 5);
    }
    // Check for email
    else if (strncmp(line, "Email:", 6) == 0) {
        strcpy(r->email, line + 6);
    }
    // Check for phone
    else if (strncmp(line, "Phone:", 6) == 0) {
        strcpy(r->phone, line + 6);
    }
    // Check for skills
    else if (strncmp(line, "Skills:", 7) == 0) {
        extract_skills(line + 7, r);
    }
}

void extract_skills(char *line, Resume *r) {
    char *token;
    token = strtok(line, ",");
    while (token != NULL && r->skill_count < MAX_SKILLS) {
        strcpy(r->skills[r->skill_count++], token);
        token = strtok(NULL, ",");
    }
}

void print_resume(const Resume *r) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);
    printf("Skills:\n");
    for (int i = 0; i < r->skill_count; i++) {
        printf(" - %s\n", r->skills[i]);
    }
}