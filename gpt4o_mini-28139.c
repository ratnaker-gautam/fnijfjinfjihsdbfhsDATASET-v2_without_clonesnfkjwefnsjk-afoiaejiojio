//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define NAME_BUFFER 100
#define EMAIL_BUFFER 100
#define PHONE_BUFFER 20

typedef struct {
    char name[NAME_BUFFER];
    char email[EMAIL_BUFFER];
    char phone[PHONE_BUFFER];
} Resume;

int isValidEmail(const char *email) {
    const char *at = strchr(email, '@');
    if (at && (at != email) && (strchr(at, '.') != NULL))
        return 1;
    return 0;
}

int isValidPhone(const char *phone) {
    for (int i = 0; phone[i]; i++) {
        if (!isdigit(phone[i]) && phone[i] != '+' && phone[i] != '-') 
            return 0;
    }
    return 1;
}

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int nameSet = 0, emailSet = 0, phoneSet = 0;

    while (fgets(line, sizeof(line), file)) {
        // Trim newline characters
        line[strcspn(line, "\r\n")] = 0;

        // Parse Name
        if (!nameSet && strncmp(line, "Name: ", 6) == 0) {
            strncpy(resume->name, line + 6, NAME_BUFFER);
            nameSet = 1;
        }

        // Parse Email
        if (!emailSet && strncmp(line, "Email: ", 7) == 0) {
            strncpy(resume->email, line + 7, EMAIL_BUFFER);
            if (!isValidEmail(resume->email)) {
                fprintf(stderr, "Invalid email format: %s\n", resume->email);
            } else {
                emailSet = 1;
            }
        }

        // Parse Phone
        if (!phoneSet && strncmp(line, "Phone: ", 7) == 0) {
            strncpy(resume->phone, line + 7, PHONE_BUFFER);
            if (!isValidPhone(resume->phone)) {
                fprintf(stderr, "Invalid phone number format: %s\n", resume->phone);
            } else {
                phoneSet = 1;
            }
        }
    }
    fclose(file);
}

void printResume(const Resume *resume) {
    printf("\nParsed Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
}

int main() {
    Resume resume = {"", "", ""};
    const char *filename = "resume.txt";

    printf("Welcome to the Resume Parsing System!\n");
    printf("Let's extract some amazing details from your resume!\n");

    parseResume(filename, &resume);
    printResume(&resume);

    return 0;
}