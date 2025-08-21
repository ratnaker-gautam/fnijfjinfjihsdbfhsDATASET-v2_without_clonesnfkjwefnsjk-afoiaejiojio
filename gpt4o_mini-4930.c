//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 1024
#define MAX_NAME_SIZE 128
#define MAX_EMAIL_SIZE 128
#define MAX_PHONE_SIZE 20
#define MAX_SKILL_SIZE 256

typedef struct {
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
    char phone[MAX_PHONE_SIZE];
    char skills[MAX_SKILL_SIZE][10][MAX_SKILL_SIZE]; // Each resume can have up to 10 skills
    int skill_count;
} Resume;

void parse_resume(const char *resume_content, Resume *resume) {
    char *line, *token;
    char *content_copy = strdup(resume_content);
    
    line = strtok(content_copy, "\n");
    while (line != NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            resume->skill_count = 0;
            token = strtok(line + 7, ", ");
            while (token != NULL && resume->skill_count < 10) {
                sscanf(token, "%[^\n]", resume->skills[resume->skill_count++]);
                token = strtok(NULL, ", ");
            }
        }
        line = strtok(NULL, "\n");
    }
    free(content_copy);
}

void print_resume(const Resume *resume) {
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

int main() {
    const char *resume_text =
        "Name: Donald Knuth\n"
        "Email: knuth@stanford.edu\n"
        "Phone: (123) 456-7890\n"
        "Skills: C, Algorithms, Typesetting, TeX";

    Resume *my_resume = malloc(sizeof(Resume));
    if (my_resume == NULL) {
        fprintf(stderr, "Memory allocation error.\n");
        return EXIT_FAILURE;
    }

    parse_resume(resume_text, my_resume);
    print_resume(my_resume);

    free(my_resume);
    return EXIT_SUCCESS;
}