//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_SKILL_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_NAME_LENGTH];
    int skill_count;
} Resume;

// Function Declarations
void initialize_resume(Resume *resume);
void parse_resume(const char *filename, Resume *resume);
void print_resume(const Resume *resume);
void clean_string(char *str);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume my_resume;
    initialize_resume(&my_resume);
    parse_resume(argv[1], &my_resume);
    print_resume(&my_resume);

    return EXIT_SUCCESS;
}

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        clean_string(line);
        if (strstr(line, "Name:") == line) {
            strcpy(resume->name, line + 5); // Length of "Name: "
        } else if (strstr(line, "Email:") == line) {
            strcpy(resume->email, line + 6); // Length of "Email: "
        } else if (strstr(line, "Phone:") == line) {
            strcpy(resume->phone, line + 6); // Length of "Phone: "
        } else if (strstr(line, "Skills:") == line) {
            char *skill = strtok(line + 7, ","); // Length of "Skills: "
            while (skill != NULL && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count], skill);
                resume->skill_count++;
                skill = strtok(NULL, ",");
            }
        }
    }
    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

void clean_string(char *str) {
    // Remove newline characters from string if present
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}