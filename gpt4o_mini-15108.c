//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EDU 5

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[MAX_EDU][50];
    char skills[MAX_SKILLS][50];
    int edu_count;
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    strcpy(resume->name, "Not Provided");
    strcpy(resume->email, "Not Provided");
    strcpy(resume->phone, "Not Provided");
    resume->edu_count = 0;
    resume->skill_count = 0;
}

void parse_line(Resume *resume, const char *line) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strncmp(line, "Education:", 11) == 0) {
        if (resume->edu_count < MAX_EDU) {
            sscanf(line + 11, "%[^\n]", resume->education[resume->edu_count]);
            resume->edu_count++;
        }
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *skill = strtok(line + 7, ",");
        while (skill != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(skill, "%[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            skill = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("--------------------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education:\n");
    for (int i = 0; i < resume->edu_count; i++) {
        printf("  %d. %s\n", i + 1, resume->education[i]);
    }
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  %d. %s\n", i + 1, resume->skills[i]);
    }
    printf("--------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Resume resume;
    initialize_resume(&resume);
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(&resume, line);
    }

    fclose(file);
    print_resume(&resume);

    return EXIT_SUCCESS;
}