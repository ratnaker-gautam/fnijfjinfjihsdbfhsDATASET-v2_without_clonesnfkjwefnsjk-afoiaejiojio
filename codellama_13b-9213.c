//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_LINE_LENGTH 1000
#define MAX_TOKEN_LENGTH 20

struct email {
    char from[MAX_TOKEN_LENGTH];
    char to[MAX_TOKEN_LENGTH];
    char subject[MAX_LINE_LENGTH];
    char body[MAX_LINE_LENGTH];
};

struct email_list {
    struct email emails[MAX_EMAILS];
    int num_emails;
};

void read_email_file(const char *file_name, struct email_list *list) {
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;

        // Skip blank lines
        if (line[0] == '\n') {
            continue;
        }

        // Read the from address
        char *from = strtok(line, " ");
        if (from == NULL) {
            fprintf(stderr, "Error parsing email at line %d: missing from address\n", line_num);
            exit(EXIT_FAILURE);
        }

        // Read the to address
        char *to = strtok(NULL, " ");
        if (to == NULL) {
            fprintf(stderr, "Error parsing email at line %d: missing to address\n", line_num);
            exit(EXIT_FAILURE);
        }

        // Read the subject
        char *subject = strtok(NULL, " ");
        if (subject == NULL) {
            fprintf(stderr, "Error parsing email at line %d: missing subject\n", line_num);
            exit(EXIT_FAILURE);
        }

        // Read the body
        char *body = strtok(NULL, "\n");
        if (body == NULL) {
            fprintf(stderr, "Error parsing email at line %d: missing body\n", line_num);
            exit(EXIT_FAILURE);
        }

        // Add the email to the list
        if (list->num_emails >= MAX_EMAILS) {
            fprintf(stderr, "Error parsing email at line %d: too many emails\n", line_num);
            exit(EXIT_FAILURE);
        }
        strcpy(list->emails[list->num_emails].from, from);
        strcpy(list->emails[list->num_emails].to, to);
        strcpy(list->emails[list->num_emails].subject, subject);
        strcpy(list->emails[list->num_emails].body, body);
        list->num_emails++;
    }

    fclose(fp);
}

void print_email(const struct email *email) {
    printf("From: %s\n", email->from);
    printf("To: %s\n", email->to);
    printf("Subject: %s\n", email->subject);
    printf("Body: %s\n", email->body);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <email_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct email_list list;
    list.num_emails = 0;
    read_email_file(argv[1], &list);

    for (int i = 0; i < list.num_emails; i++) {
        print_email(&list.emails[i]);
    }

    return 0;
}