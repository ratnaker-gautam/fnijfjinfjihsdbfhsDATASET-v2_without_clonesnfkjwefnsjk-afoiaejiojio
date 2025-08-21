//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: high level of detail
// Email Client Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define constants
#define MAX_LINE_LEN 256
#define MAX_SUBJECT_LEN 100
#define MAX_FROM_LEN 100
#define MAX_TO_LEN 100
#define MAX_MESSAGE_LEN 500

// Define data structures
struct email {
    char subject[MAX_SUBJECT_LEN];
    char from[MAX_FROM_LEN];
    char to[MAX_TO_LEN];
    char message[MAX_MESSAGE_LEN];
};

// Define functions
void print_email(struct email *e) {
    printf("Subject: %s\nFrom: %s\nTo: %s\n\n%s\n", e->subject, e->from, e->to, e->message);
}

void parse_email(char *line, struct email *e) {
    // Parse subject
    int i = 0;
    while (line[i] != '\n') {
        e->subject[i] = line[i];
        i++;
    }
    e->subject[i] = '\0';

    // Parse from
    i++;
    while (line[i] != '\n') {
        e->from[i - i] = line[i];
        i++;
    }
    e->from[i - i] = '\0';

    // Parse to
    i++;
    while (line[i] != '\n') {
        e->to[i - i] = line[i];
        i++;
    }
    e->to[i - i] = '\0';

    // Parse message
    i++;
    while (line[i] != '\0') {
        e->message[i - i] = line[i];
        i++;
    }
    e->message[i - i] = '\0';
}

int main() {
    // Initialize email
    struct email e;

    // Read email from stdin
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Parse email
        parse_email(line, &e);

        // Print email
        print_email(&e);
    }

    return 0;
}