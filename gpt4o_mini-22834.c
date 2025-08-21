//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EDUCATION 5

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[MAX_SKILLS][30];
    int skill_count;
    char education[MAX_EDUCATION][50];
    int education_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    // Parse name
    if (strncmp(line, "Name:", 5) == 0) {
        strncpy(resume->name, line + 5, 49);
        resume->name[49] = '\0';
    }
    // Parse email
    else if (strncmp(line, "Email:", 6) == 0) {
        strncpy(resume->email, line + 6, 49);
        resume->email[49] = '\0';
    }
    // Parse phone
    else if (strncmp(line, "Phone:", 6) == 0) {
        strncpy(resume->phone, line + 6, 19);
        resume->phone[19] = '\0';
    }
    // Parse skills
    else if (strncmp(line, "Skills:", 7) == 0) {
        char *token = strtok(line + 7, ", ");
        resume->skill_count = 0;

        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count], token, 29);
            resume->skills[resume->skill_count][29] = '\0';
            resume->skill_count++;
            token = strtok(NULL, ", ");
        }
    }
    // Parse education
    else if (strncmp(line, "Education:", 10) == 0) {
        char *token = strtok(line + 10, ", ");
        resume->education_count = 0;

        while (token != NULL && resume->education_count < MAX_EDUCATION) {
            strncpy(resume->education[resume->education_count], token, 49);
            resume->education[resume->education_count][49] = '\0';
            resume->education_count++;
            token = strtok(NULL, ", ");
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
        if (i < resume->skill_count - 1) printf(", ");
    }
    printf("\n");

    printf("Education: ");
    for (int i = 0; i < resume->education_count; i++) {
        printf("%s", resume->education[i]);
        if (i < resume->education_count - 1) printf(", ");
    }
    printf("\n");
}

void parse_resume(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    Resume resume = {0};
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    fclose(file);
    print_resume(&resume);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    parse_resume(argv[1]);
    return 0;
}