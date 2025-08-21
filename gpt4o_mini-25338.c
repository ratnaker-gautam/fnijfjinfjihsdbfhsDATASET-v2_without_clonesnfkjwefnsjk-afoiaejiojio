//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define BUFFER_SIZE 1024

typedef struct {
    char name[50];
    char email[50];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume->name, 0, sizeof(resume->name));
    memset(resume->email, 0, sizeof(resume->email));
    resume->skill_count = 0;
    for (int i = 0; i < MAX_SKILLS; i++) {
        memset(resume->skills[i], 0, sizeof(resume->skills[i]));
    }
}

int parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Skills:")) {
            char *skill_token = strtok(line + 7, ", ");
            while (skill_token && resume->skill_count < MAX_SKILLS) {
                strncpy(resume->skills[resume->skill_count++], skill_token, 29);
                skill_token = strtok(NULL, ", ");
            }
        }
    }
    
    return 0;
}

void display_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    FILE *file;
    Resume resume;

    initialize_resume(&resume);

    char file_name[100];
    printf("Enter the resume file name: ");
    fgets(file_name, sizeof(file_name), stdin);
    file_name[strcspn(file_name, "\n")] = 0; // Remove newline

    file = fopen(file_name, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", file_name);
        return EXIT_FAILURE;
    }

    if (parse_resume(file, &resume) != 0) {
        fprintf(stderr, "Error parsing resume.\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);
    
    display_resume(&resume);
    
    return EXIT_SUCCESS;
}