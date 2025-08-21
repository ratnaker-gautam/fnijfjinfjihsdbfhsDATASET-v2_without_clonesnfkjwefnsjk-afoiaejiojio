//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 15
#define SKILL_LENGTH 100
#define SKILLS_SIZE 10

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
    char skills[SKILLS_SIZE][SKILL_LENGTH];
    int skill_count;
} Resume;

// Function prototypes
void parse_resume(const char *filename, Resume *resume);
void print_resume(const Resume *resume);
void extract_skills(const char *line, Resume *resume);
void trim_newline(char *str);

int main() {
    Resume resume;
    resume.skill_count = 0;

    const char *filename = "resume.txt"; // Input file name
    parse_resume(filename, &resume);
    print_resume(&resume);

    return 0;
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    int stage = 0; // 0: Name, 1: Email, 2: Phone, 3: Skills

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        
        if (stage == 0) {
            strcpy(resume->name, line);
            stage++;
        } else if (stage == 1) {
            strcpy(resume->email, line);
            stage++;
        } else if (stage == 2) {
            strcpy(resume->phone, line);
            stage++;
        } else if (stage == 3) {
            extract_skills(line, resume);
        }
    }

    fclose(file);
}

void extract_skills(const char *line, Resume *resume) {
    if (resume->skill_count < SKILLS_SIZE) {
        strcpy(resume->skills[resume->skill_count], line);
        resume->skill_count++;
    } else {
        fprintf(stderr, "Warning: Maximum skill count reached. Ignoring extra skills.\n");
    }
}

void print_resume(const Resume *resume) {
    printf("Parsed Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");

    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
}

void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}