//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 256
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[5][30];
    int skillCount;
} Resume;

Resume resumes[MAX_RESUMES];
int resumeCount = 0;

void parseLine(char *line, Resume *resume);
void recursiveParse(FILE *file);
void printResumes();
void processFile(const char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resumes_file>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    printResumes();
    
    return 0;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    recursiveParse(file);
    
    fclose(file);
}

void recursiveParse(FILE *file) {
    char line[MAX_LINE_LEN];
    
    if (fgets(line, MAX_LINE_LEN, file)) {
        Resume resume;
        memset(&resume, 0, sizeof(Resume));
        
        parseLine(line, &resume);
        resumes[resumeCount++] = resume;

        // Call recursively for the next resume
        recursiveParse(file);
    }
}

void parseLine(char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        char *skill = strtok(line + 7, ","); // Get everything after "Skills: "
        while (skill != NULL && resume->skillCount < 5) {
            strcpy(resume->skills[resume->skillCount++], skill);
            skill = strtok(NULL, ",");
        }
    }
}

void printResumes() {
    printf("Parsed Resumes:\n");
    for (int i = 0; i < resumeCount; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skillCount; j++) {
            printf("%s", resumes[i].skills[j]);
            if (j < resumes[i].skillCount - 1) printf(", ");
        }
        printf("\n\n");
    }
}