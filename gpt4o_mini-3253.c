//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
    char education[MAX_LENGTH];
} Resume;

// Function prototypes
void parseResume(char *filename, Resume *resumes, int *count);
void extractField(const char *line, const char *prefix, char *target);
void printResumes(const Resume *resumes, int count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_LINES];
    int count = 0;

    parseResume(argv[1], resumes, &count);
    printResumes(resumes, count);

    return EXIT_SUCCESS;
}

void parseResume(char *filename, Resume *resumes, int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    int line_num = 0;

    while (fgets(line, sizeof(line), file)) {
        line_num++;
        if (strncmp(line, "Name:", 5) == 0) {
            extractField(line, "Name:", resumes[*count].name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            extractField(line, "Email:", resumes[*count].email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            extractField(line, "Phone:", resumes[*count].phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            extractField(line, "Skills:", resumes[*count].skills);
        } else if (strncmp(line, "Education:", 10) == 0) {
            extractField(line, "Education:", resumes[*count].education);
        } else if (strcmp(line, "END\n") == 0) {
            (*count)++;
        }
    }

    fclose(file);
}

void extractField(const char *line, const char *prefix, char *target) {
    strcpy(target, line + strlen(prefix));
    // Remove newline if present
    char *newline = strchr(target, '\n');
    if (newline) *newline = '\0';
}

void printResumes(const Resume *resumes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("  Name: %s\n", resumes[i].name);
        printf("  Email: %s\n", resumes[i].email);
        printf("  Phone: %s\n", resumes[i].phone);
        printf("  Skills: %s\n", resumes[i].skills);
        printf("  Education: %s\n", resumes[i].education);
        printf("\n");
    }
}