//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define DELIMITER ":"

typedef struct {
    char from[MAX_LINE_LENGTH];
    char to[MAX_LINE_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_LINE_LENGTH];
} Email;

void parse_email(Email *email, char *line) {
    char *delimiter = strchr(line, DELIMITER);
    if (delimiter == NULL) {
        return;
    }

    *delimiter = '\0';
    strcpy(email->from, line);
    strcpy(email->to, delimiter + 1);

    delimiter = strchr(email->to, DELIMITER);
    if (delimiter == NULL) {
        return;
    }

    *delimiter = '\0';
    strcpy(email->subject, delimiter + 1);

    delimiter = strchr(email->subject, DELIMITER);
    if (delimiter == NULL) {
        return;
    }

    *delimiter = '\0';
    strcpy(email->body, delimiter + 1);
}

void print_email(Email *email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body:\n%s\n", email->body);
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    Email email;

    input_file = fopen("emails.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        parse_email(&email, line);
        print_email(&email);
    }

    fclose(input_file);
    return 0;
}