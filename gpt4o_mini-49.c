//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[5][50]; // Up to 5 skills
    int skill_count;
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;

void parse_line(const char* line, Resume* resume) {
    if (strstr(line, "Name:") == line) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") == line) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") == line) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:") == line) {
        char skills_line[MAX_LINE_LENGTH];
        sscanf(line, "Skills: %[^\n]", skills_line);
        char* token = strtok(skills_line, ", ");
        while (token != NULL && resume->skill_count < 5) {
            strncpy(resume->skills[resume->skill_count], token, 50);
            resume->skill_count++;
            token = strtok(NULL, ", ");
        }
    }
}

void print_resume(const Resume* resume) {
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) printf(", ");
    }
    printf("\n--------------------------------\n");
}

void load_resumes(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    Resume resume;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") == line) {
            // New resume entry
            if (resume_count > 0) {
                print_resume(&resume); // Print previous resume
            }
            memset(&resume, 0, sizeof(resume)); // Reset resume data
            resume.skill_count = 0;
        }
        parse_line(line, &resume);
    }
    // Print the last resume
    if (resume_count > 0) {
        print_resume(&resume);
    }
    fclose(file);
}

void save_resumes(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    for (int i = 0; i < resume_count; i++) {
        fprintf(file, "Name: %s\n", resumes[i].name);
        fprintf(file, "Email: %s\n", resumes[i].email);
        fprintf(file, "Phone: %s\n", resumes[i].phone);
        fprintf(file, "Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            fprintf(file, "%s", resumes[i].skills[j]);
            if (j < resumes[i].skill_count - 1) fprintf(file, ", ");
        }
        fprintf(file, "\n\n");
    }
    fclose(file);
}

int main() {
    const char* filename = "resumes.txt";
    
    printf("Loading resumes from: %s\n", filename);
    load_resumes(filename);
    
    // Demonstrative resume entries
    strcpy(resumes[0].name, "Alice Johnson");
    strcpy(resumes[0].email, "alice@example.com");
    strcpy(resumes[0].phone, "123-456-7890");
    resumes[0].skill_count = 3;
    strcpy(resumes[0].skills[0], "C Programming");
    strcpy(resumes[0].skills[1], "Data Structures");
    strcpy(resumes[0].skills[2], "Algorithms");
    
    strcpy(resumes[1].name, "Bob Smith");
    strcpy(resumes[1].email, "bob@example.com");
    strcpy(resumes[1].phone, "098-765-4321");
    resumes[1].skill_count = 2;
    strcpy(resumes[1].skills[0], "Python");
    strcpy(resumes[1].skills[1], "Machine Learning");
    
    resume_count = 2;  // Set total resumes

    // Save resumes after demo entry
    save_resumes("output_resumes.txt");
    
    return 0;
}