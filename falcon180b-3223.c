//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECTS 100
#define MAX_RECIPIENTS 1000
#define MAX_LINES 10000

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_LINE_LENGTH];
} recipient;

typedef struct {
    char *lines[MAX_LINES];
    int line_count;
} message;

void add_recipient(recipient *recipients, int *num_recipients, char *email, char *subject) {
    strcpy(recipients[*num_recipients].email, email);
    strcpy(recipients[*num_recipients].subject, subject);
    (*num_recipients)++;
}

void add_message_line(message *message, int *line_count, char *line) {
    if (*line_count >= MAX_LINES) {
        printf("Error: message too long\n");
        exit(1);
    }
    message->lines[*line_count] = strdup(line);
    (*line_count)++;
}

void send_message(recipient *recipients, int num_recipients, message *message) {
    printf("Sending message:\n");
    printf("To: ");
    for (int i = 0; i < num_recipients; i++) {
        printf("%s (%s)\n", recipients[i].email, recipients[i].subject);
    }
    printf("Subject: %s\n", message->lines[0]);
    printf("Message:\n");
    for (int i = 1; i < message->line_count; i++) {
        printf("%s\n", message->lines[i]);
    }
}

int main() {
    recipient recipients[MAX_RECIPIENTS];
    int num_recipients = 0;
    message message;
    message.line_count = 0;

    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ",\n");
        while (token!= NULL) {
            if (num_recipients >= MAX_RECIPIENTS) {
                printf("Error: too many recipients\n");
                exit(1);
            }
            char *email = strtok(token, " ");
            char *subject = strtok(NULL, " ");
            add_recipient(recipients, &num_recipients, email, subject);
            token = strtok(NULL, ",\n");
        }
        add_message_line(&message, &message.line_count, line);
    }

    fclose(input_file);

    send_message(recipients, num_recipients, &message);

    return 0;
}