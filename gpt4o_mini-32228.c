//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EXPERIENCE 5

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[2][100];
    char skills[MAX_SKILLS][50];
    char experience[MAX_EXPERIENCE][100];
    int skill_count;
    int experience_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Strip newline character from the line
        line[strcspn(line, "\n")] = '\0';

        // Parsing logic based on keywords
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %[^\n]", resume->education[resume->skill_count]);
            resume->skill_count++;
        } else if (strstr(line, "Skill:") != NULL) {
            sscanf(line, "Skill: %[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
        } else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %[^\n]", resume->experience[resume->experience_count]);
            resume->experience_count++;
        }
    }

    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education:\n");
    for (int i = 0; i < 2 && resume->education[i][0]; i++) {
        printf("  - %s\n", resume->education[i]);
    }

    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }

    printf("Experience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf("  - %s\n", resume->experience[i]);
    }
}

int main() {
    Resume myResume;
    memset(&myResume, 0, sizeof(myResume)); // Initialize the resume with zeros

    const char *filename = "resume.txt";
    parse_resume(filename, &myResume);
    
    printf("Parsed Resume:\n");
    print_resume(&myResume);

    return 0;
}