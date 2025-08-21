//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 2048
#define MAX_NAME 50
#define MAX_SKILLS 10
#define MAX_EXPERIENCE 5

typedef struct {
    char name[MAX_NAME];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skill_count;
    char experience[MAX_EXPERIENCE][MAX_LENGTH];
    int experience_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skill:") != NULL) {
        if (resume->skill_count < MAX_SKILLS) {
            sscanf(line, "Skill: %[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
        }
    } else if (strstr(line, "Experience:") != NULL) {
        if (resume->experience_count < MAX_EXPERIENCE) {
            sscanf(line, "Experience: %[^\n]", resume->experience[resume->experience_count]);
            resume->experience_count++;
        }
    }
}

void print_resume(Resume *resume) {
    printf("--------------------------------------------------\n");
    printf("                      Resume                       \n");
    printf("--------------------------------------------------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("\nSkills:\n");
    
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    
    printf("\nExperience:\n");
    
    for (int i = 0; i < resume->experience_count; i++) {
        printf(" - %s\n", resume->experience[i]);
    }

    printf("--------------------------------------------------\n");
}

int main() {
    Resume resume;
    memset(&resume, 0, sizeof(Resume)); // Initialize the resume struct

    printf("Enter resume details (end with 'END'):\n");

    char line[MAX_LENGTH];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "END", 3) == 0) break; // End input on "END"
        parse_line(line, &resume);
    }
    
    print_resume(&resume);
    return 0;
}