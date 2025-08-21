//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: irregular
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

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        trim_whitespace(line);
        
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(resume->name, line + 5);
        } else if (strncmp(line, "Email:", 6) == 0) {
            strcpy(resume->email, line + 6);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *token = strtok(line + 7, ", ");
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                trim_whitespace(token);
                strcpy(resume->skills[resume->skill_count++], token);
                token = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills:\n");

    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume my_resume;
    parse_resume(argv[1], &my_resume);
    display_resume(&my_resume);
    
    return EXIT_SUCCESS;
}