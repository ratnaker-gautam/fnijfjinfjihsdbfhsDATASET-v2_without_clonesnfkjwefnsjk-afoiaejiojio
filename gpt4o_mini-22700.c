//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 256
#define MAX_EMAIL_LENGTH 256
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_EDUCATION 5
#define MAX_WORK_EXPERIENCE 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
    char education[MAX_EDUCATION][MAX_LINE_LENGTH];
    int education_count;
    char work_experience[MAX_WORK_EXPERIENCE][MAX_LINE_LENGTH];
    int work_experience_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parse_line(Resume *resume, char *line) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        char *token = strtok(line + 7, ","); // Start after "Skills: "
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count], token, MAX_LINE_LENGTH);
            resume->skills[resume->skill_count][strcspn(resume->skills[resume->skill_count], "\n")] = 0; // Remove newline
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Education:")) {
        char *token = strtok(line + 11, ","); // Start after "Education: "
        while (token != NULL && resume->education_count < MAX_EDUCATION) {
            strncpy(resume->education[resume->education_count], token, MAX_LINE_LENGTH);
            resume->education[resume->education_count][strcspn(resume->education[resume->education_count], "\n")] = 0; // Remove newline
            resume->education_count++;
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Work Experience:")) {
        char *token = strtok(line + 17, ","); // Start after "Work Experience: "
        while (token != NULL && resume->work_experience_count < MAX_WORK_EXPERIENCE) {
            strncpy(resume->work_experience[resume->work_experience_count], token, MAX_LINE_LENGTH);
            resume->work_experience[resume->work_experience_count][strcspn(resume->work_experience[resume->work_experience_count], "\n")] = 0; // Remove newline
            resume->work_experience_count++;
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("--------------- Resume ---------------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
    
    printf("Education:\n");
    for (int i = 0; i < resume->education_count; i++) {
        printf("- %s\n", resume->education[i]);
    }
    
    printf("Work Experience:\n");
    for (int i = 0; i < resume->work_experience_count; i++) {
        printf("- %s\n", resume->work_experience[i]);
    }
    printf("--------------------------------------\n");
}

void parse_resume_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    Resume resume;
    initialize_resume(&resume);
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(&resume, line);
    }
    
    fclose(file);
    print_resume(&resume);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    parse_resume_file(argv[1]);
    return EXIT_SUCCESS;
}