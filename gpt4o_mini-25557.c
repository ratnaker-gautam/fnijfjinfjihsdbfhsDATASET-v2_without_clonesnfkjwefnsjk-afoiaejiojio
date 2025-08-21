//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char email[MAX_NAME_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume->name, 0, MAX_NAME_LENGTH);
    resume->age = 0;
    memset(resume->email, 0, MAX_NAME_LENGTH);
    resume->skill_count = 0;
}

void parse_resume(const char *resume_text, Resume *resume) {
    const char *name_start = strstr(resume_text, "Name: ");
    const char *age_start = strstr(resume_text, "Age: ");
    const char *email_start = strstr(resume_text, "Email: ");
    const char *skills_start = strstr(resume_text, "Skills: ");
    
    if (name_start) {
        sscanf(name_start + 6, "%[^\n]", resume->name);
    }
    if (age_start) {
        sscanf(age_start + 6, "%d", &resume->age);
    }
    if (email_start) {
        sscanf(email_start + 7, "%[^\n]", resume->email);
    }
    if (skills_start) {
        char skills_raw[MAX_RESUME_LENGTH];
        sscanf(skills_start + 8, "%[^\n]", skills_raw);
        char *token = strtok(skills_raw, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strcpy(resume->skills[resume->skill_count++], token);
            token = strtok(NULL, ",");
        }
    }
}

void display_resume(const Resume *resume) {
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Age: %d\n", resume->age);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

char* read_resume_file(const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", file_path);
        return NULL;
    }

    char *content = malloc(MAX_RESUME_LENGTH);
    if (content == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    fread(content, sizeof(char), MAX_RESUME_LENGTH, file);
    fclose(file);

    return content;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *resume_text = read_resume_file(argv[1]);
    if (resume_text == NULL) {
        return EXIT_FAILURE;
    }

    Resume resume;
    initialize_resume(&resume);
    parse_resume(resume_text, &resume);
    display_resume(&resume);

    free(resume_text);
    return EXIT_SUCCESS;
}