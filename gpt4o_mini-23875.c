//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SKILLS 10
#define NAME_REGEX "^(.*)$"
#define EMAIL_REGEX "([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,})"
#define PHONE_REGEX "([+]?\\d{1,3}[-.\\s]?\\(?\\d{1,4}?[-.\\s]?\\d{1,4}[-.\\s]?\\d{1,9})"
#define SKILLS_START "Skills:"

typedef struct Resume {
    char name[100];
    char email[100];
    char phone[20];
    char skills[MAX_SKILLS][50];
    int skills_count;
} Resume;

void parse_line(const char *line, Resume *resume) {
    regex_t regex;
    regmatch_t matches[10];

    // Matching name
    if (regcomp(&regex, NAME_REGEX, REG_EXTENDED) == 0) {
        if (regexec(&regex, line, 10, matches, 0) == 0) {
            snprintf(resume->name, sizeof(resume->name), "%s", line);
        }
        regfree(&regex);
    }

    // Matching email
    if (regcomp(&regex, EMAIL_REGEX, REG_ICASE) == 0) {
        if (regexec(&regex, line, 10, matches, 0) == 0) {
            snprintf(resume->email, sizeof(resume->email), "%s", line);
        }
        regfree(&regex);
    }

    // Matching phone
    if (regcomp(&regex, PHONE_REGEX, REG_ICASE) == 0) {
        if (regexec(&regex, line, 10, matches, 0) == 0) {
            snprintf(resume->phone, sizeof(resume->phone), "%s", line);
        }
        regfree(&regex);
    }
}

void parse_skills(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    int skills_found = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, SKILLS_START) != NULL) {
            while (fgets(line, sizeof(line), file) && skills_found < MAX_SKILLS) {
                line[strcspn(line, "\n")] = 0; // Remove newline character
                snprintf(resume->skills[skills_found++], sizeof(resume->skills[skills_found]), "%s", line);
            }
            resume->skills_count = skills_found;
            break;
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skills_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open resume file");
        return 1;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume));

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }

    rewind(file);
    parse_skills(file, &resume);
    fclose(file);

    print_resume(&resume);

    return 0;
}