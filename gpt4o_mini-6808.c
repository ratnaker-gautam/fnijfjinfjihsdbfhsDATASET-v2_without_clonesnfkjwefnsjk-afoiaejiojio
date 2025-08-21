//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_EDUCATIONS 5

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    char education[MAX_EDUCATIONS][MAX_LINE_LENGTH];
    int skill_count;
    int education_count;
} Resume;

void initResume(Resume *resume) {
    strcpy(resume->name, "");
    strcpy(resume->email, "");
    strcpy(resume->phone, "");
    resume->skill_count = 0;
    resume->education_count = 0;
}

void parseResumeLine(Resume *resume, char *line) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        char *token = strtok(line + 7, ",");
        while (token && resume->skill_count < MAX_SKILLS) {
            sscanf(token, " %[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Education:")) {
        char *token = strtok(line + 11, ",");
        while (token && resume->education_count < MAX_EDUCATIONS) {
            sscanf(token, " %[^\n]", resume->education[resume->education_count]);
            resume->education_count++;
            token = strtok(NULL, ",");
        }
    }
}

void printResume(const Resume *resume) {
    printf("\nParsed Resume Information:\n");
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
    printf("\n");
    
    printf("Education: ");
    for (int i = 0; i < resume->education_count; i++) {
        printf("%s", resume->education[i]);
        if (i < resume->education_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void readResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parseResumeLine(resume, line);
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    initResume(&resume);
    
    readResume(argv[1], &resume);
    printResume(&resume);
    
    return EXIT_SUCCESS;
}