//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_RESUME_LENGTH 10000

typedef struct {
    char name[MAX_WORD_LENGTH];
    char address[MAX_LINE_LENGTH];
    char phone[MAX_WORD_LENGTH];
    char email[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
} resume;

void initializeResume(resume* r) {
    memset(r->name, 0, MAX_WORD_LENGTH);
    memset(r->address, 0, MAX_LINE_LENGTH);
    memset(r->phone, 0, MAX_WORD_LENGTH);
    memset(r->email, 0, MAX_LINE_LENGTH);
    memset(r->education, 0, MAX_LINE_LENGTH);
    memset(r->experience, 0, MAX_LINE_LENGTH);
}

void parseName(char* line, resume* r) {
    char* token = strtok(line, " ");
    strcpy(r->name, token);
}

void parseAddress(char* line, resume* r) {
    char* token = strtok(line, ",");
    strcpy(r->address, token);
}

void parsePhone(char* line, resume* r) {
    char* token = strtok(line, " ");
    strcpy(r->phone, token);
}

void parseEmail(char* line, resume* r) {
    char* token = strtok(line, " ");
    strcpy(r->email, token);
}

void parseEducation(char* line, resume* r) {
    char* token = strtok(line, ",");
    strcpy(r->education, token);
}

void parseExperience(char* line, resume* r) {
    char* token = strtok(line, ",");
    strcpy(r->experience, token);
}

void parseResume(char* filename, resume* r) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            parseName(line, r);
        } else if (strstr(line, "Address:")!= NULL) {
            parseAddress(line, r);
        } else if (strstr(line, "Phone:")!= NULL) {
            parsePhone(line, r);
        } else if (strstr(line, "Email:")!= NULL) {
            parseEmail(line, r);
        } else if (strstr(line, "Education:")!= NULL) {
            parseEducation(line, r);
        } else if (strstr(line, "Experience:")!= NULL) {
            parseExperience(line, r);
        }
    }

    fclose(file);
}

void printResume(resume* r) {
    printf("Name: %s\n", r->name);
    printf("Address: %s\n", r->address);
    printf("Phone: %s\n", r->phone);
    printf("Email: %s\n", r->email);
    printf("Education: %s\n", r->education);
    printf("Experience: %s\n", r->experience);
}

int main() {
    resume r;
    initializeResume(&r);

    parseResume("example.txt", &r);

    printResume(&r);

    return 0;
}