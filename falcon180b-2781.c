//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Structure for storing the parsed data
typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    int experience;
} Resume;

// Function for parsing a line of text
int parse_line(char* line, Resume* resume) {
    int i = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        // Check for name
        if (i == 0 && strcmp(word, "Name:") == 0) {
            strcpy(resume->name, strtok(NULL, " "));
        }
        // Check for email
        else if (i == 0 && strcmp(word, "Email:") == 0) {
            strcpy(resume->email, strtok(NULL, " "));
        }
        // Check for phone number
        else if (i == 0 && strcmp(word, "Phone:") == 0) {
            strcpy(resume->phone, strtok(NULL, " "));
        }
        // Check for experience
        else if (i == 0 && strcmp(word, "Experience:") == 0) {
            resume->experience = atoi(strtok(NULL, " "));
        }
        i++;
        word = strtok(NULL, " ");
    }
    return i;
}

// Function for parsing the entire resume
int parse_resume(char* resume_text, Resume* resume) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        line_count++;
        if (line_count == 1) {
            // Parse name, email, phone, and experience from first line
            int parsed_words = parse_line(line, resume);
            if (parsed_words!= 4) {
                printf("Invalid resume format\n");
                return 0;
            }
        }
        else {
            // Ignore remaining lines
            continue;
        }
    }
    return 1;
}

int main() {
    char resume_text[MAX_LINE_LENGTH];
    Resume resume;
    printf("Enter resume text:\n");
    fgets(resume_text, MAX_LINE_LENGTH, stdin);
    if (parse_resume(resume_text, &resume)) {
        printf("Name: %s\n", resume.name);
        printf("Email: %s\n", resume.email);
        printf("Phone: %s\n", resume.phone);
        printf("Experience: %d years\n", resume.experience);
    }
    return 0;
}