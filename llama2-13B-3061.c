//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#include <stdbool.h>

#define MAX_EMAIL_LENGTH 512
#define MAX_SUBJECT_LENGTH 256
#define MAX_FROM_LENGTH 256
#define MAX_TO_LENGTH 256

// Structure to hold email data
typedef struct {
    char *subject;
    char *from;
    char *to;
    char *message;
} email_t;

// Function to read email from file
email_t read_email(const char *filename) {
    email_t email;
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening email file");
        return email;
    }

    // Read subject line
    char subject[MAX_SUBJECT_LENGTH];
    fgets(subject, MAX_SUBJECT_LENGTH, file);
    email.subject = subject;

    // Read from line
    char from[MAX_FROM_LENGTH];
    fgets(from, MAX_FROM_LENGTH, file);
    email.from = from;

    // Read to line
    char to[MAX_TO_LENGTH];
    fgets(to, MAX_TO_LENGTH, file);
    email.to = to;

    // Read message line
    char message[MAX_EMAIL_LENGTH];
    fgets(message, MAX_EMAIL_LENGTH, file);
    email.message = message;

    fclose(file);
    return email;
}

// Function to write email to file
void write_email(const char *filename, const email_t *email) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening email file");
        return;
    }

    // Write subject line
    fprintf(file, "%s\n", email->subject);

    // Write from line
    fprintf(file, "%s\n", email->from);

    // Write to line
    fprintf(file, "%s\n", email->to);

    // Write message line
    fprintf(file, "%s\n", email->message);

    fclose(file);
}

int main(void) {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    // Get list of email files from user
    char *email_files[10];
    int num_email_files = 0;
    printf("Enter list of email files ( separated by spaces): ");
    fgets(email_files, 10, stdin);
    num_email_files = sizeof(email_files) / sizeof(email_files[0]);

    // Loop through email files
    for (int i = 0; i < num_email_files; i++) {
        // Read email from file
        email_t email = read_email(email_files[i]);

        // Print email
        printf("Subject: %s\nFrom: %s\nTo: %s\nMessage: %s\n",
               email.subject, email.from, email.to, email.message);

        // Give user option to reply
        printf("Do you want to reply to this email? (y/n) ");
        char reply = getchar();
        if (reply == 'y' || reply == 'Y') {
            // Write reply to file
            write_email(email_files[i], &email);
            printf("Reply written to file %s\n", email_files[i]);
        }
    }

    // Exit ncurses
    endwin();
    return 0;
}