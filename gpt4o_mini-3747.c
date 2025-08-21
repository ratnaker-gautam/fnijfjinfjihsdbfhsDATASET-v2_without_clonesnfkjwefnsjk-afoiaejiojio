//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 20
#define SKILL_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
    char skills[MAX_SKILLS][SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        strtok(line, ":");
        strcpy(resume->name, strtok(NULL, "\n"));
    } else if (strstr(line, "Email:") == line) {
        strtok(line, ":");
        strcpy(resume->email, strtok(NULL, "\n"));
    } else if (strstr(line, "Phone:") == line) {
        strtok(line, ":");
        strcpy(resume->phone, strtok(NULL, "\n"));
    } else if (strstr(line, "Skills:") == line) {
        strtok(line, ":");
        char *skill = strtok(NULL, "\n");
        char *token = strtok(skill, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strcpy(resume->skills[resume->skill_count], token);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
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

void parse_resume_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    Resume resume = { .skill_count = 0 };

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    fclose(file);
    print_resume(&resume);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_resume_file(argv[1]);
    return EXIT_SUCCESS;
}