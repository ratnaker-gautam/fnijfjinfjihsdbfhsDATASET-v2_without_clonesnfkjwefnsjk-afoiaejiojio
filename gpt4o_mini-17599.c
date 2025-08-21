//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    char *token;
    
    // Parsing Name
    if (strncmp(line, "Name: ", 6) == 0) {
        sscanf(line + 6, "%49[^\n]", resume->name);
    }

    // Parsing Email
    if (strncmp(line, "Email: ", 7) == 0) {
        sscanf(line + 7, "%49[^\n]", resume->email);
    }

    // Parsing Phone
    if (strncmp(line, "Phone: ", 7) == 0) {
        sscanf(line + 7, "%14[^\n]", resume->phone);
    }

    // Parsing Skills
    if (strncmp(line, "Skills: ", 8) == 0) {
        token = strtok(line + 8, ", ");
        resume->skill_count = 0;
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, "%29[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ", ");
        }
    }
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
    printf("\n");
}

void read_resumes(const char *filename, Resume *resumes, int *resume_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    *resume_count = 0;
    
    while (fgets(line, sizeof(line), file) && *resume_count < MAX_RESUMES) {
        parse_line(line, &resumes[*resume_count]);
        (*resume_count)++;
        
        // Read until a blank line or EOF
        while (fgets(line, sizeof(line), file) && line[0] != '\n');
    }
    
    fclose(file);
}

void print_all_resumes(Resume *resumes, int resume_count) {
    printf("Parsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume %d:\n", i + 1);
        print_resume(&resumes[i]);
        printf("\n");
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    const char *filename = "resumes.txt"; // Input file with resumes
    read_resumes(filename, resumes, &resume_count);
    print_all_resumes(resumes, resume_count);
    
    return 0;
}