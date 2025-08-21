//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 256
#define MAX_EMAIL_LENGTH 256
#define MAX_PHONE_LENGTH 16
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume->name, 0, sizeof(resume->name));
    memset(resume->email, 0, sizeof(resume->email));
    memset(resume->phone, 0, sizeof(resume->phone));
    resume->skill_count = 0;
}

int is_valid_email(const char *email) {
    const char *at_sign = strchr(email, '@');
    const char *dot = strrchr(email, '.');
    return at_sign && dot && at_sign < dot;
}

void extract_info(const char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        strncpy(resume->name, line + 5, MAX_NAME_LENGTH - 1);
        resume->name[MAX_NAME_LENGTH - 1] = '\0';  // Null-terminate
    } else if (strstr(line, "Email:") == line) {
        strncpy(resume->email, line + 6, MAX_EMAIL_LENGTH - 1);
        resume->email[MAX_EMAIL_LENGTH - 1] = '\0';  // Null-terminate
        if (!is_valid_email(resume->email)) {
            fprintf(stderr, "Warning: Invalid email format: %s\n", resume->email);
        }
    } else if (strstr(line, "Phone:") == line) {
        strncpy(resume->phone, line + 6, MAX_PHONE_LENGTH - 1);
        resume->phone[MAX_PHONE_LENGTH - 1] = '\0';  // Null-terminate
    } else if (strstr(line, "Skills:") == line) {
        char *skill = strtok(line + 7, ",");
        while (skill && resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count++], skill, MAX_SKILL_LENGTH - 1);
            resume->skills[resume->skill_count - 1][MAX_SKILL_LENGTH - 1] = '\0';  // Null-terminate
            skill = strtok(NULL, ",");
        }
    }
}

void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        extract_info(line, resume);
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    Resume resume;
    initialize_resume(&resume);
    parse_resume(file, &resume);
    fclose(file);

    print_resume(&resume);
    return EXIT_SUCCESS;
}