//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Resume;

void trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++; // Trim leading space
    if (*str == 0) return; // All spaces
    end = str + strlen(str) - 1; // Trim trailing space
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
}

int parse_email(char *line, Resume *resume) {
    char *email_start = strstr(line, "@");
    if (email_start) {
        char *email_end = email_start;
        while (email_end > line && *(email_end - 1) != ' ') {
            email_end--;
        }
        strncpy(resume->email, email_end, email_start - email_end + strlen(email_start));
        trim_whitespace(resume->email);
        return 1;
    }
    return 0;
}

int parse_phone(char *line, Resume *resume) {
    const char *phone_prefixes[] = {"phone:", "tel:", "contact:", "mobile:"};
    for (int i = 0; i < 4; i++) {
        if (strstr(line, phone_prefixes[i]) != NULL) {
            char *phone_start = strchr(line, ':') + 1; // Start after ':'
            strncpy(resume->phone, phone_start, MAX_PHONE_LENGTH - 1);
            trim_whitespace(resume->phone);
            return 1;
        }
    }
    return 0;
}

void print_resume(Resume *resume) {
    printf("Parsed Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trim_whitespace(line);
        if (strlen(resume->name) == 0) {
            strncpy(resume->name, line, MAX_NAME_LENGTH - 1);
            trim_whitespace(resume->name);
        } else if (parse_email(line, resume) == 1) {
            // Email parsed.
        } else if (parse_phone(line, resume) == 1) {
            // Phone parsed.
        }
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    Resume resume = {0}; // Initialize resume with empty strings
    parse_resume(argv[1], &resume);
    print_resume(&resume);

    return 0;
}