//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Struct to hold resume information
typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    char address[MAX_WORD_LENGTH];
    char education[MAX_WORD_LENGTH];
    char experience[MAX_WORD_LENGTH];
} Resume;

// Function to split a string into words
void split_string(char* str, char** words) {
    int count = 0;
    char* current_word = strtok(str, " ");
    while (current_word!= NULL) {
        words[count] = current_word;
        count++;
        current_word = strtok(NULL, " ");
    }
    words[count] = NULL;
}

// Function to get the value of a specific field in the resume
char* get_value(char* str, char* field) {
    char* value = NULL;
    char* current_word = strtok(str, " ");
    while (current_word!= NULL) {
        if (strcmp(current_word, field) == 0) {
            value = strtok(NULL, " ");
            break;
        }
        current_word = strtok(NULL, " ");
    }
    return value;
}

// Function to parse a resume and fill in the Resume struct
void parse_resume(char* resume_text, Resume* resume) {
    char* words[6];
    split_string(resume_text, words);
    strcpy(resume->name, words[0]);
    strcpy(resume->email, words[1]);
    strcpy(resume->phone, words[2]);
    strcpy(resume->address, words[3]);
    strcpy(resume->education, words[4]);
    strcpy(resume->experience, words[5]);
}

// Function to print the resume information
void print_resume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

// Main function to demonstrate parsing a resume
int main() {
    char resume_text[] = "John Doe john.doe@example.com 555-555-5555 123 Main St. B.S. in Computer Science 5 years experience in software development";
    Resume resume;
    parse_resume(resume_text, &resume);
    print_resume(&resume);
    return 0;
}