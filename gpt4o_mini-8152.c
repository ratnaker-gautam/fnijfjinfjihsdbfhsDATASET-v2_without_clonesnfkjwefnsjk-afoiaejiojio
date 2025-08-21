//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Max sizes for fields
#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 15
#define MAX_EDU_LEN 200
#define MAX_SKILLS_LEN 500

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char education[MAX_EDU_LEN];
    char skills[MAX_SKILLS_LEN];
} Resume;

// Function prototypes
void parseResume(const char *filename, Resume *resume);
void printResume(const Resume *resume);
void clearString(char *str, int len);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return 1;
    }

    Resume myResume;
    clearString(myResume.name, MAX_NAME_LEN);
    clearString(myResume.email, MAX_EMAIL_LEN);
    clearString(myResume.phone, MAX_PHONE_LEN);
    clearString(myResume.education, MAX_EDU_LEN);
    clearString(myResume.skills, MAX_SKILLS_LEN);

    parseResume(argv[1], &myResume);
    printResume(&myResume);

    return 0;
}

// Function to parse the resume
void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Education:")) {
            sscanf(line, "Education: %[^\n]", resume->education);
        } else if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %[^\n]", resume->skills);
        }
    }

    fclose(file);
}

// Function to print the resume
void printResume(const Resume *resume) {
    printf("\n==================== Resume ====================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("=================================================\n");
}

// Helper function to clear strings
void clearString(char *str, int len) {
    for (int i = 0; i < len; i++) {
        str[i] = '\0';
    }
}