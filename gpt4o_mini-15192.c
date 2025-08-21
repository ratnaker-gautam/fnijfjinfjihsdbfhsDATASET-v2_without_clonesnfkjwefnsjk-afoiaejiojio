//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SKILLS 10

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

void parse_line(Resume *resume, const char *line) {
    // Check for name
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    }
    // Check for email
    else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    }
    // Check for phone number
    else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    }
    // Check for skills
    else if (strstr(line, "Skills:") != NULL) {
        char *token = strtok(line + 7, ", ");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strcpy(resume->skills[resume->skill_count], token);
            resume->skill_count++;
            token = strtok(NULL, ", ");
        }
    }
}

void display_resume(const Resume *resume) {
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

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Resume resume = {0};
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        parse_line(&resume, line);
    }

    fclose(file);
    display_resume(&resume);
    
    return EXIT_SUCCESS;
}