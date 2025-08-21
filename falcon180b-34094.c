//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
} Resume;

void readResume(Resume *resume, FILE *file) {
    char line[MAX_LINE_LENGTH];
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (i == 0) {
            // Name
            strcpy(resume->name, line);
        } else if (i == 1) {
            // Email
            strcpy(resume->email, line);
        } else if (i == 2) {
            // Phone
            strcpy(resume->phone, line);
        } else if (i == 3) {
            // Address
            strcpy(resume->address, line);
        } else if (i == 4) {
            // Experience
            strcpy(resume->experience, line);
        }
        i++;
    }
}

void printResume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    Resume resume;
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    readResume(&resume, file);
    fclose(file);
    printResume(&resume);
    return 0;
}