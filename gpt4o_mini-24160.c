//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 15
#define MAX_RESUMES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;

// Function prototypes
void parseResume(const char *filePath);
void extractDetails(char *line);
void displayResumes();
void trimWhitespace(char *str);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file1> <resume_file2> ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        parseResume(argv[i]);
    }

    displayResumes();
    return 0;
}

void parseResume(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        trimWhitespace(line);
        extractDetails(line);
    }

    fclose(file);
}

void extractDetails(char *line) {
    if (strstr(line, "Name:")) {
        strcpy(resumes[resume_count].name, line + 5);
    } else if (strstr(line, "Email:")) {
        strcpy(resumes[resume_count].email, line + 6);
    } else if (strstr(line, "Phone:")) {
        strcpy(resumes[resume_count].phone, line + 6);
        resume_count++; // Increment after a complete entry
    }
}

void displayResumes() {
    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s", resumes[i].name);
        printf("Email: %s", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("------------------------\n");
    }
}

void trimWhitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++; // Trim leading space
    if (*str == 0) return; // All spaces

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; // Trim trailing space
    end[1] = '\0'; // Null terminate string after last non-space character
}