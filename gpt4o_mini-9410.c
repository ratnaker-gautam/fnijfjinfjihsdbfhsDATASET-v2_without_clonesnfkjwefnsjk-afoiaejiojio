//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 512

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[5][50]; // max 5 skills
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    strcpy(resume->name, "N/A");
    strcpy(resume->email, "N/A");
    strcpy(resume->phone, "N/A");
    resume->skill_count = 0;
}

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") == line) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") == line) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") == line) {
        char *token = strtok(line + 7, ","); // Skip "Skills:"
        while (token != NULL && resume->skill_count < 5) {
            strcpy(resume->skills[resume->skill_count++], token);
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("\nParsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s%s", resume->skills[i], (i < resume->skill_count - 1) ? ", " : "\n");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    file = fopen("resumes.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file resumes.txt\n");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) && resume_count < MAX_RESUMES) {
        if (line[0] == '\n') {
            continue; // Skip empty lines
        }

        if (resume_count == 0 || strcmp(resumes[resume_count - 1].name, "N/A") != 0) {
            initialize_resume(&resumes[resume_count]);
        }
        
        parse_line(line, &resumes[resume_count]);
        
        if (line[0] == '\n') {
            resume_count++;
        }
    }
    fclose(file);

    // Print all resumes
    for (int i = 0; i <= resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}