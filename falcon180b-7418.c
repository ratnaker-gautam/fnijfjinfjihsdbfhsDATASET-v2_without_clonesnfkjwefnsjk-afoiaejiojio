//Falcon-180B DATASET v1.0 Category: Email Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUBJECT_LENGTH 1024
#define MAX_BODY_LENGTH 1024*1024

struct message {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    struct message *next;
};

struct message *head = NULL;

void add_message(char *subject, char *body) {
    struct message *new_message = malloc(sizeof(struct message));
    if (new_message == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    strcpy(new_message->subject, subject);
    strcpy(new_message->body, body);
    new_message->next = head;
    head = new_message;
}

void print_messages() {
    struct message *current_message = head;
    while (current_message!= NULL) {
        printf("Subject: %s\n", current_message->subject);
        printf("Body:\n%s\n", current_message->body);
        printf("\n");
        current_message = current_message->next;
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int in_body = 0;
    int body_length = 0;

    file = fopen("messages.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open messages.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (in_body) {
            body_length += strlen(line);
            if (body_length > MAX_BODY_LENGTH) {
                printf("Error: Message body is too long\n");
                exit(1);
            }
            strcat(body, line);
        } else if (line[0] == 'S') {
            strcpy(subject, &line[1]);
            in_body = 1;
        }
    }

    if (in_body) {
        add_message(subject, body);
    } else {
        printf("Error: Invalid message format\n");
    }

    fclose(file);
    print_messages();

    return 0;
}