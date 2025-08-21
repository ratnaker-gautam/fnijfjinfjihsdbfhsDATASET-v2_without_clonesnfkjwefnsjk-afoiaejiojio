//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_SKILL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILL_LENGTH][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") != NULL) {
        char skills_line[MAX_LINE_LENGTH];
        sscanf(line, "Skills: %[^\n]", skills_line);
        
        char *skill = strtok(skills_line, ",");
        while (skill != NULL) {
            strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LENGTH);
            resume->skill_count++;
            skill = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%s", resume->skills[i]);
    }
    printf("\n");
}

void read_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        parse_resume_line(line, resume);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume = { .skill_count = 0 };
    read_resume(argv[1], &resume);
    print_resume(&resume);

    return EXIT_SUCCESS;
}