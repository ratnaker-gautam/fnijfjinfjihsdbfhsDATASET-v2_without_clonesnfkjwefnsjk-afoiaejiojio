//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

Resume* parse_resume(const char* resume_text);
void print_resume(const Resume* resume);
void free_resume(Resume* resume);

int main(void) {
    const char* sample_resume = 
        "Name: Donald Knuth\n"
        "Email: donald.knuth@example.com\n"
        "Phone: 123-456-7890\n"
        "Skills: Algorithm Design, Mathematical Analysis, Programming Languages\n";
    
    Resume* resume = parse_resume(sample_resume);
    
    if (resume != NULL) {
        print_resume(resume);
        free_resume(resume);
    } else {
        fprintf(stderr, "Failed to parse resume.\n");
    }
    
    return 0;
}

Resume* parse_resume(const char* resume_text) {
    Resume* resume = (Resume*)malloc(sizeof(Resume));
    if (resume == NULL) {
        return NULL;
    }

    // Initialize the resume fields
    resume->skill_count = 0;

    // Tokenize and parse the resume_text
    char* line = strtok((char*)resume_text, "\n");
    while (line != NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char* skill_token = strtok(line + 8, ",");
            while (skill_token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(skill_token, " %49[^\n]", resume->skills[resume->skill_count]);
                resume->skill_count++;
                skill_token = strtok(NULL, ",");
            }
        }
        line = strtok(NULL, "\n");
    }

    return resume;
}

void print_resume(const Resume* resume) {
    printf("Parsed Resume:\n");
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
    printf("\n");
}

void free_resume(Resume* resume) {
    free(resume);
}