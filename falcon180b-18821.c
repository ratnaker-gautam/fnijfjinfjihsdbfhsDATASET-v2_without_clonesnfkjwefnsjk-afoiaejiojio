//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_EMAIL_LENGTH (MAX_SUBJECT_LENGTH + MAX_BODY_LENGTH + 50)

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char from[MAX_EMAIL_LENGTH];
    char to[MAX_EMAIL_LENGTH];
} email_t;

int main() {
    email_t email;
    char input[MAX_EMAIL_LENGTH];
    char *subject_start, *body_start, *from_start, *to_start;
    int subject_length, body_length, from_length, to_length;

    printf("Enter an email (From: To: Subject: Body):\n");
    fgets(input, MAX_EMAIL_LENGTH, stdin);

    // Parse the input
    subject_start = strstr(input, "Subject:");
    body_start = strstr(input, "Body:");
    from_start = strstr(input, "From:");
    to_start = strstr(input, "To:");

    // Extract the subject
    subject_length = (int) (subject_start - input);
    strncpy(email.subject, input, subject_length);
    email.subject[subject_length] = '\0';

    // Extract the body
    body_length = (int) (body_start - input);
    strncpy(email.body, input, body_length);
    email.body[body_length] = '\0';

    // Extract the from address
    from_length = (int) (from_start - input);
    strncpy(email.from, input, from_length);
    email.from[from_length] = '\0';

    // Extract the to address
    to_length = (int) (to_start - input);
    strncpy(email.to, input, to_length);
    email.to[to_length] = '\0';

    // Print the email details
    printf("Subject: %s\n", email.subject);
    printf("Body: %s\n", email.body);
    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);

    return 0;
}