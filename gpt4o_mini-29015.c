//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUME_LENGTH 2048
#define MAX_NAME_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[5][MAX_SKILL_LENGTH]; // Assume a max of 5 skills
    int skill_count;
} Resume;

void clearResume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parseLine(Resume *resume, const char *line) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Skills:")) {
        char *skills = strchr(line, ':') + 1; // Get the skills part
        char *token = strtok(skills, ",");
        while (token != NULL && resume->skill_count < 5) {
            sscanf(token, " %[^\n]", resume->skills[resume->skill_count++]);
            token = strtok(NULL, ",");
        }
    }
}

void printResume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Phone: %s\n", resume->phone);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Resume resume;

    clearResume(&resume);
    file = fopen("resume.txt", "r");

    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        parseLine(&resume, line);
    }

    fclose(file);
    
    printResume(&resume);

    return EXIT_SUCCESS;
}