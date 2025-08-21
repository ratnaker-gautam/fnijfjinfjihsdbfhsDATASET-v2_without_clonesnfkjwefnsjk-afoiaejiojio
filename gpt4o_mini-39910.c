//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[100];
    char experience[300];
    char skills[200];
} Resume;

void printIntro();
void inputResumeData(Resume *resume);
void printResume(const Resume *resume);
void parseLine(const char *line, Resume *resume);
void startRomanticJourney();

int main() {
    startRomanticJourney();
    
    Resume resume = { "", "", "", "", "", "" };

    printIntro();

    inputResumeData(&resume);
    printResume(&resume);

    return 0;
}

void startRomanticJourney() {
    printf("Welcome to the enchanting world of Resume Parsing!\n");
    printf("Here, we unfold stories of passion and career aspirations.\n\n");
}

void printIntro() {
    printf("In the realm of job applications, love is in the details...\n");
    printf("Let us begin your journey toward the perfect resume.\n");
    printf("Please provide the following details:\n\n");
}

void inputResumeData(Resume *resume) {
    char line[MAX_LENGTH];

    printf("1. Enter your name: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
    
    printf("2. Enter your email: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
    
    printf("3. Enter your phone number: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
    
    printf("4. Enter your education background: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
    
    printf("5. Enter your work experience: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
    
    printf("6. Enter your skills: ");
    fgets(line, sizeof(line), stdin);
    parseLine(line, resume);
}

void parseLine(const char *line, Resume *resume) {
    if (strcmp(line, "\n") == 0) return; // Ignore empty lines

    if (strlen(resume->name) == 0) {
        strncpy(resume->name, line, sizeof(resume->name));
    } else if (strlen(resume->email) == 0) {
        strncpy(resume->email, line, sizeof(resume->email));
    } else if (strlen(resume->phone) == 0) {
        strncpy(resume->phone, line, sizeof(resume->phone));
    } else if (strlen(resume->education) == 0) {
        strncpy(resume->education, line, sizeof(resume->education));
    } else if (strlen(resume->experience) == 0) {
        strncpy(resume->experience, line, sizeof(resume->experience));
    } else if (strlen(resume->skills) == 0) {
        strncpy(resume->skills, line, sizeof(resume->skills));
    }
}

void printResume(const Resume *resume) {
    printf("\n--- Your Romantic Resume ---\n");
    printf("Name: %s", resume->name);
    printf("Email: %s", resume->email);
    printf("Phone: %s", resume->phone);
    printf("Education: %s", resume->education);
    printf("Experience: %s", resume->experience);
    printf("Skills: %s", resume->skills);
    printf("\n--- Journey ends here, may love and success find you! ---\n");
}