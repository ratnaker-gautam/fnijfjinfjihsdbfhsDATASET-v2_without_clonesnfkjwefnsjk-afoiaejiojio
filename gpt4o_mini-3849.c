//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define MAX_SKILLS 10
#define MAX_RESUMES 100

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skill_count;
} Resume;

int parse_resume(const char *filename, Resume *resume);
void normalize_string(char *str);
void print_resume(const Resume *resume);
void free_resumes(Resume *resumes, int count);

int main() {
    char *filenames[MAX_RESUMES] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt"
    };
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    for (int i = 0; i < 3; i++) {
        if (parse_resume(filenames[i], &resumes[resume_count])) {
            resume_count++;
        } else {
            printf("Failed to parse %s\n", filenames[i]);
        }
    }

    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    free_resumes(resumes, resume_count);
    return 0;
}

int parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }

    char line[MAX_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        normalize_string(line);
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:") != NULL) {
            char *token = strtok(line + 8, ",");
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count], token);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
        }
    }
    
    fclose(file);
    return 1;
}

void normalize_string(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (!isspace((unsigned char)*src) || (dst != str && !isspace((unsigned char)*(dst - 1)))) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

void print_resume(const Resume *resume) {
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
    printf("\n\n");
}

void free_resumes(Resume *resumes, int count) {
    // Since we do not dynamically allocate, we don't need to free anything in this simple implementation.
}