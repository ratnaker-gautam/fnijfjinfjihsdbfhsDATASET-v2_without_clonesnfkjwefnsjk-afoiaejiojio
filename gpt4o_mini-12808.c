//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

// Function to parse the resume file
Resume parse_resume(const char *filename) {
    Resume resume;
    resume.skill_count = 0;
    char line[MAX_LINE_LENGTH];

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, " %[^\n]", resume.name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, " %[^\n]", resume.email);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *token = strtok(line + 7, ",");
            while (token != NULL && resume.skill_count < MAX_SKILLS) {
                sscanf(token, " %[^\n]", resume.skills[resume.skill_count++]);
                token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
    return resume;
}

// Function to display the parsed resume details
void display_resume(const Resume *resume) {
    printf("*******************************\n");
    printf("           RESUME               \n");
    printf("*******************************\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
    printf("*******************************\n");
}

// Main function - Entry point of the program
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Starting the Resume Parsing System!\n");
    Resume my_resume = parse_resume(argv[1]);
    display_resume(&my_resume);

    printf("Resume Parsed Successfully! 🎉\n");
    return EXIT_SUCCESS;
}