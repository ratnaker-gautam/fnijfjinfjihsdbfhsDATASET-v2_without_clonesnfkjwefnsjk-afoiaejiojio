//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_EDUCATION_LENGTH 200
#define MAX_EXPERIENCE_LENGTH 200
#define MAX_RESUME_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

int is_email_valid(const char *email) {
    const char *at = strchr(email, '@');
    const char *dot = strrchr(email, '.');
    return at && dot && at < dot;
}

void extract_resume_info(const char *resume_text, Resume *resume) {
    const char *line = strtok((char *)resume_text, "\n");
    while (line != NULL) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
            if (!is_email_valid(resume->email)) {
                printf("Invalid email format.\n");
                strcpy(resume->email, "N/A");
            }
        } else if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %[^\n]", resume->education);
        } else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %[^\n]", resume->experience);
        }
        line = strtok(NULL, "\n");
    }
}

void print_resume_info(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char resume_text[MAX_RESUME_LENGTH] = {0};
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        strncat(resume_text, line, sizeof(resume_text) - strlen(resume_text) - 1);
    }
    
    fclose(file);

    Resume parsed_resume;
    memset(&parsed_resume, 0, sizeof(parsed_resume));
    
    extract_resume_info(resume_text, &parsed_resume);
    print_resume_info(&parsed_resume);

    return EXIT_SUCCESS;
}