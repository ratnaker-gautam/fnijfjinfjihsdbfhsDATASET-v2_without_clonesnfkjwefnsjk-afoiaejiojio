//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EXPERIENCES 5

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[MAX_SKILLS][30];
    int skill_count;
    char experiences[MAX_EXPERIENCES][100];
    int experience_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
    resume->skill_count = 0;
    resume->experience_count = 0;
}

void parse_line(Resume *resume, const char *line) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") != NULL) {
        char skill[30];
        char *token = strtok(line + strlen("Skills: "), ", ");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, "%s", skill);
            strcpy(resume->skills[resume->skill_count++], skill);
            token = strtok(NULL, ", ");
        }
    } else if (strstr(line, "Experience:") != NULL) {
        char experience[100];
        sscanf(line, "Experience: %[^\n]", experience);
        if (resume->experience_count < MAX_EXPERIENCES) {
            strcpy(resume->experiences[resume->experience_count++], experience);
        }
    }
}

void display_resume(const Resume *resume) {
    printf("----- Resume -----\n");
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
    printf("\nExperience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf(" - %s\n", resume->experiences[i]);
    }
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(resume, line);
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    Resume resume;
    initialize_resume(&resume);
    
    parse_resume(argv[1], &resume);
    
    display_resume(&resume);
    
    return EXIT_SUCCESS;
}