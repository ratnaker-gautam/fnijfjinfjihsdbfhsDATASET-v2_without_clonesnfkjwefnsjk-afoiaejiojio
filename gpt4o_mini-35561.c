//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100
#define MAX_SKILLS 10
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
    char skills[MAX_SKILLS][NAME_LENGTH];
    int skill_count;
} Resume;

void init_resume(Resume *resume) {
    memset(resume->name, 0, NAME_LENGTH);
    memset(resume->email, 0, EMAIL_LENGTH);
    memset(resume->phone, 0, PHONE_LENGTH);
    resume->skill_count = 0;
}

void parse_resume_line(char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") != NULL) {
        char skill_list[MAX_LINE_LENGTH];
        sscanf(line, "Skills: %[^\n]", skill_list);
        char *token = strtok(skill_list, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, " %[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    }
}

void display_resume(const Resume *resume) {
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
    printf("\n\n");
}

void parse_resumes(const char *filename, Resume *resumes, int *resume_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    init_resume(&resumes[*resume_count]);
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') {
            (*resume_count)++;
            init_resume(&resumes[*resume_count]);
        }
        parse_resume_line(line, &resumes[*resume_count]);
    }
    
    fclose(file);
}

void futuristic_system() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    parse_resumes("resumes.txt", resumes, &resume_count);

    printf("Welcome to the Futuristic Resume Parsing System!\n");
    printf("Number of resumes parsed: %d\n", resume_count + 1);
    printf("Here are the parsed resumes:\n\n");
    
    for (int i = 0; i <= resume_count; i++) {
        display_resume(&resumes[i]);
    }

    printf("Thank you for using our Futuristic Resume Parsing System!\n");
}

int main() {
    futuristic_system();
    return 0;
}