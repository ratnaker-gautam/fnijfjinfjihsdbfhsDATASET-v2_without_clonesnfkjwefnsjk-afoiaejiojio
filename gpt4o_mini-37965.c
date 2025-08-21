//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LEN 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LEN];
    int skill_count;
} Resume;

void parse_line(const char *line, Resume *resume);
void extract_name(const char *line, Resume *resume);
void extract_email(const char *line, Resume *resume);
void extract_phone(const char *line, Resume *resume);
void extract_skills(const char *line, Resume *resume);
void print_resume(const Resume *resume);
void initialize_resume(Resume *resume);
void trim_whitespace(char *str);

int main() {
    FILE *file;
    char line[MAX_RESUME_LENGTH];
    Resume resume;
    
    initialize_resume(&resume);
    
    // Reading a resume from a file
    file = fopen("resume.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }
    
    while (fgets(line, sizeof(line), file)) {
        trim_whitespace(line);
        parse_line(line, &resume);
    }
    
    fclose(file);
    
    print_resume(&resume);
    
    return EXIT_SUCCESS;
}

void parse_line(const char *line, Resume *resume) {
    // Simple parsing logic based on keywords
    if (strstr(line, "Name:") != NULL) {
        extract_name(line, resume);
    } else if (strstr(line, "Email:") != NULL) {
        extract_email(line, resume);
    } else if (strstr(line, "Phone:") != NULL) {
        extract_phone(line, resume);
    } else if (strstr(line, "Skills:") != NULL) {
        extract_skills(line, resume);
    }
}

void extract_name(const char *line, Resume *resume) {
    sscanf(line, "Name: %[^\n]", resume->name);
}

void extract_email(const char *line, Resume *resume) {
    sscanf(line, "Email: %[^\n]", resume->email);
}

void extract_phone(const char *line, Resume *resume) {
    sscanf(line, "Phone: %[^\n]", resume->phone);
}

void extract_skills(const char *line, Resume *resume) {
    const char *start = strstr(line, "Skills:") + 8; // 8 to skip "Skills: "
    char *skill = strtok((char *)start, ",");
    
    while (skill != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LEN - 1);
        trim_whitespace(resume->skills[resume->skill_count]);
        resume->skills[resume->skill_count][MAX_SKILL_LEN - 1] = '\0'; // Null-terminate
        resume->skill_count++;
        skill = strtok(NULL, ",");
    }
}

void print_resume(const Resume *resume) {
    printf("======== Resume ========\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
    
    printf("=========================\n");
}

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
    resume->skill_count = 0;
}

void trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return; // All spaces
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
}