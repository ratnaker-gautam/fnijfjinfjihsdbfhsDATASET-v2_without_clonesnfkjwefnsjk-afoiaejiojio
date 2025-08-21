//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EXPERIENCE 5
#define MAX_EDUCATION 5
#define MAX_RESUME_LENGTH 1024

typedef struct {
    char company[100];
    char job_title[50];
    char start_date[20];
    char end_date[20];
    char description[200];
} Experience;

typedef struct {
    char degree[50];
    char institution[100];
    char graduation_year[20];
} Education;

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char skills[MAX_SKILLS][50];
    int skill_count;
    Experience experiences[MAX_EXPERIENCE];
    int experience_count;
    Education educations[MAX_EDUCATION];
    int education_count;
} Resume;

void parse_resume_line(char *line, Resume *resume) {
    // Simple parsing logic for specific lines
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *skill = strtok(line + 7, ",");
        while (skill != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(skill, "%[^\n]", resume->skills[resume->skill_count++]);
            skill = strtok(NULL, ",");
        }
    } else if (strncmp(line, "Experience:", 11) == 0) {
        Experience *exp = &resume->experiences[resume->experience_count++];
        sscanf(line + 11, "%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]", 
               exp->company, exp->job_title, exp->start_date, exp->end_date, exp->description);
    } else if (strncmp(line, "Education:", 10) == 0) {
        Education *edu = &resume->educations[resume->education_count++];
        sscanf(line + 10, "%[^|]|%[^|]|%[^\n]", 
               edu->degree, edu->institution, edu->graduation_year);
    }
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) printf(", ");
    }
    printf("\n");

    printf("Experience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        Experience *exp = &resume->experiences[i];
        printf("  %s | %s | %s to %s\n    %s\n", 
               exp->company, exp->job_title, exp->start_date, exp->end_date, exp->description);
    }

    printf("Education:\n");
    for (int i = 0; i < resume->education_count; i++) {
        Education *edu = &resume->educations[i];
        printf("  %s, %s | %s\n", 
               edu->degree, edu->institution, edu->graduation_year);
    }
}

void parse_resume_file(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];

    // Initialize resume structure
    memset(resume, 0, sizeof(Resume));

    while (fgets(line, sizeof(line), file)) {
        parse_resume_line(line, resume);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    parse_resume_file(argv[1], &resume);
    print_resume(&resume);

    return EXIT_SUCCESS;
}