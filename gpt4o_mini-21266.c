//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 2048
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

void parse_resume(const char *text, Resume *resume) {
    char *line = strtok((char *)text, "\n");
    
    // Parse Name
    if (line != NULL) {
        strncpy(resume->name, line, MAX_NAME_LENGTH);
        line = strtok(NULL, "\n");
    }
    
    // Parse Email
    if (line != NULL) {
        strncpy(resume->email, line, MAX_EMAIL_LENGTH);
        line = strtok(NULL, "\n");
    }
    
    // Parse Phone
    if (line != NULL) {
        strncpy(resume->phone, line, MAX_PHONE_LENGTH);
        line = strtok(NULL, "\n");
    }
    
    // Parse Skills
    resume->skill_count = 0;
    while (line != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], line, MAX_SKILL_LENGTH);
        resume->skill_count++;
        line = strtok(NULL, "\n");
    }
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

void read_resume_from_file(const char *filename, char *buffer) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    size_t bytes_read = fread(buffer, sizeof(char), MAX_RESUME_LENGTH, file);
    buffer[bytes_read] = '\0'; // Null-terminate the string
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char resume_text[MAX_RESUME_LENGTH];
    read_resume_from_file(argv[1], resume_text);

    Resume resume;
    parse_resume(resume_text, &resume);
    print_resume(&resume);

    return EXIT_SUCCESS;
}