//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LINES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[5][50];
    int skill_count;
} Resume;

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void trim_newline(char *str) {
    str[strcspn(str, "\n")] = 0; // Remove newline character
}

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "name:") != NULL) {
        sscanf(line, "name: %[^\n]", resume->name);
    } else if (strstr(line, "email:") != NULL) {
        sscanf(line, "email: %[^\n]", resume->email);
    } else if (strstr(line, "phone:") != NULL) {
        sscanf(line, "phone: %[^\n]", resume->phone);
    } else if (strstr(line, "skills:") != NULL) {
        char *token = strtok(line + 7, ",");
        while (token && resume->skill_count < 5) {
            trim_newline(token);
            strncpy(resume->skills[resume->skill_count++], token, 50);
            token = strtok(NULL, ",");
        }
    }
}

void display_resume(const Resume *resume) {
    printf("\n==============================\n");
    printf("Resume Details\n");
    printf("==============================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("==============================\n");
}

int main() {
    FILE *file;
    Resume resume;
    resume.skill_count = 0;

    // Open the resume file
    file = fopen("resume.txt", "r");
    if (!file) {
        perror("Failed to open resume file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        parse_line(line, &resume);
    }
    
    fclose(file);

    // Display parsed resume
    display_resume(&resume);

    return EXIT_SUCCESS;
}