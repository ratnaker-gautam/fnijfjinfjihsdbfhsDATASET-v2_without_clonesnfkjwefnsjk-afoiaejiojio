//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skillCount;
} Resume;

// Function to trim newline characters
void trimNewline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL)
        *pos = '\0';
}

// Function to parse a line and extract skill
void parseSkill(char *line, Resume *resume) {
    if (resume->skillCount < MAX_SKILLS) {
        strcpy(resume->skills[resume->skillCount], line);
        resume->skillCount++;
    } else {
        printf("Skill limit reached!\n");
    }
}

// Function to parse resume from file
void parseResume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(resume->name, line + 5);
        } else if (strncmp(line, "Email:", 6) == 0) {
            strcpy(resume->email, line + 6);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            strcpy(resume->phone, line + 6);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            // skills section starts
            continue;
        } else if (resume->skillCount < MAX_SKILLS) { // Taking skills lines
            parseSkill(line, resume);
        }
    }
}

// Function to display parsed resume
void displayResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skillCount; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
}

// Main function to orchestrate parsing and display
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    Resume resume = {0}; // Initialize resume
    parseResume(file, &resume);
    fclose(file);

    // Shape shifting
    printf("\n--- Resume Parsed Successfully ---\n");
    displayResume(&resume);

    // Extra functionality: transformation of resume format
    FILE *jsonFile = fopen("resume.json", "w");
    if (!jsonFile) {
        perror("Could not create JSON file");
        return EXIT_FAILURE;
    }

    fprintf(jsonFile, "{\n");
    fprintf(jsonFile, "  \"name\": \"%s\",\n", resume.name);
    fprintf(jsonFile, "  \"email\": \"%s\",\n", resume.email);
    fprintf(jsonFile, "  \"phone\": \"%s\",\n", resume.phone);
    fprintf(jsonFile, "  \"skills\": [\n");

    for (int i = 0; i < resume.skillCount; i++) {
        fprintf(jsonFile, "    \"%s\"%s\n", resume.skills[i], 
                (i < resume.skillCount - 1) ? "," : "");
    }

    fprintf(jsonFile, "  ]\n");
    fprintf(jsonFile, "}\n");
    fclose(jsonFile);

    printf("Resume has been transformed to JSON format successfully!\n");

    return EXIT_SUCCESS;
}