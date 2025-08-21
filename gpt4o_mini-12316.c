//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void init_resume(Resume *resume) {
    strcpy(resume->name, "Not provided");
    strcpy(resume->email, "Not provided");
    strcpy(resume->phone, "Not provided");
    resume->skill_count = 0;
}

void add_skill(Resume *resume, const char *skill) {
    if (resume->skill_count < MAX_SKILLS) {
        strcpy(resume->skills[resume->skill_count++], skill);
    }
}

void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char *token = strtok(line + 7, ",");
            while (token != NULL) {
                add_skill(resume, token);
                token = strtok(NULL, ",");
            }
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    init_resume(&resume);

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    parse_resume(file, &resume);
    fclose(file);
    
    print_resume(&resume);
    return EXIT_SUCCESS;
}