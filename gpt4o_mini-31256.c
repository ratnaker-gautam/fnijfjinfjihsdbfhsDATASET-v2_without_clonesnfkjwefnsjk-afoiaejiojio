//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void initializeResume(Resume *resume) {
    memset(resume->name, 0, sizeof(resume->name));
    memset(resume->email, 0, sizeof(resume->email));
    memset(resume->phone, 0, sizeof(resume->phone));
    resume->skill_count = 0;
}

void parseLine(char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strstr(line, "Email:") == line) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strstr(line, "Phone:") == line) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") == line) {
        char *token = strtok(line + 7, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, "%[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void printResume(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void loadResumeFromFile(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseLine(line, resume);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    initializeResume(&resume);
    loadResumeFromFile(argv[1], &resume);
    printResume(&resume);
    
    return EXIT_SUCCESS;
}