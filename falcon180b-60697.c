//Falcon-180B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024

// Function prototypes
int main(int argc, char **argv);
int get_input(char *buffer, int max_size);
void send_email(char *to, char *subject, char *body);

int main(int argc, char **argv) {
    char input_buffer[MAX_LINE_LEN];
    char to[MAX_LINE_LEN];
    char subject[MAX_LINE_LEN];
    char body[MAX_LINE_LEN];

    // Get recipient email address
    printf("Enter recipient email address: ");
    get_input(to, MAX_LINE_LEN);

    // Get email subject
    printf("Enter email subject: ");
    get_input(subject, MAX_LINE_LEN);

    // Get email body
    printf("Enter email body: ");
    get_input(body, MAX_LINE_LEN);

    // Send email
    send_email(to, subject, body);

    return 0;
}

int get_input(char *buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = getchar())!= '\n') {
        if (index >= max_size - 1) {
            printf("Error: Input too long.\n");
            exit(1);
        }
        buffer[index++] = ch;
    }

    buffer[index] = '\0';

    return index;
}

void send_email(char *to, char *subject, char *body) {
    char command[MAX_LINE_LEN];

    // Compose email command
    sprintf(command, "echo \"%s\" | mail -s \"%s\" %s", body, subject, to);

    // Execute email command
    system(command);
}