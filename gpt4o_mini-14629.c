//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUMES 100
#define MAX_SIZE 1024
#define MAX_KEYWORDS 10

typedef struct {
    char name[MAX_SIZE];
    char email[MAX_SIZE];
    char skills[MAX_KEYWORDS][MAX_SIZE];
    int skill_count;
} Resume;

void parse_resume(const char* text, Resume* resume) {
    char* line;
    char* token;
    char* ptr;

    // Copy the text to a mutable string
    char* mutable_text = strdup(text);
    
    // Extract name
    line = strtok(mutable_text, "\n");
    strncpy(resume->name, line, MAX_SIZE);
    
    // Extract email
    line = strtok(NULL, "\n");
    strncpy(resume->email, line, MAX_SIZE);
    
    // Extract skills
    resume->skill_count = 0;
    while ((line = strtok(NULL, "\n")) != NULL && resume->skill_count < MAX_KEYWORDS) {
        token = strtok(line, ",");
        while (token != NULL && resume->skill_count < MAX_KEYWORDS) {
            // Clean skill text
            ptr = token;
            while (*ptr) {
                *ptr = tolower((unsigned char)*ptr);
                ptr++;
            }
            strncpy(resume->skills[resume->skill_count], token, MAX_SIZE);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }

    free(mutable_text);
}

void display_resume(const Resume* resume) {
    printf("=== Cyberpunk Resume ===\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    char* resumes[MAX_RESUMES];
    int resume_count = 0;

    // Sample resumes (in a real-world case, these would be loaded from files or databases)
    resumes[resume_count++] = "Neo\nneo@matrix.com\nHacker, Cybersecurity, Virtual Reality";
    resumes[resume_count++] = "Morpheus\nmorpheus@freedom.com\nLeadership, Strategy, Combat";
    resumes[resume_count++] = "Trinity\ntrinity@resistance.com\nHacking, Firearms, Martial Arts";

    Resume parsed_resumes[MAX_RESUMES];

    for (int i = 0; i < resume_count; i++) {
        parse_resume(resumes[i], &parsed_resumes[i]);
        display_resume(&parsed_resumes[i]);
        printf("\n");
    }

    return 0;
}