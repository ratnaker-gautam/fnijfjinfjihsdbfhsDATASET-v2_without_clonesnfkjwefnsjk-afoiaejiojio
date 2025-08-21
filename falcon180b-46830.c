//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAIL_LENGTH 100

// Function prototypes
void read_email(FILE *fp, char *email);
int is_valid_email(char *email);

int main() {
    char email[MAX_EMAIL_LENGTH];
    char line[MAX_LINE_LENGTH];
    FILE *fp;

    // Open email file for reading
    fp = fopen("emails.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open email file.\n");
        return 1;
    }

    // Read emails from file
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        read_email(fp, email);
        printf("Email: %s\n", email);
    }

    // Close email file
    fclose(fp);

    return 0;
}

void read_email(FILE *fp, char *email) {
    char line[MAX_LINE_LENGTH];

    // Read email line by line
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Remove newline character from line
        line[strcspn(line, "\n")] = '\0';

        // Check if line is blank
        if (line[0] == '\0') {
            continue;
        }

        // Check if line is a valid email address
        if (is_valid_email(line)) {
            strcpy(email, line);
            return;
        }
    }
}

int is_valid_email(char *email) {
    // TODO: Implement email validation logic
    return 1;
}