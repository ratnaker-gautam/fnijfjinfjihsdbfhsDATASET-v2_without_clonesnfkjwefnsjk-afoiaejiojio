//Falcon-180B DATASET v1.0 Category: Email Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 10240

struct email {
    char from[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
};

struct email *email_list;
int email_count;

void add_email(char *from, char *subject, char *body) {
    struct email *new_email;
    new_email = (struct email*)malloc(sizeof(struct email));
    strcpy(new_email->from, from);
    strcpy(new_email->subject, subject);
    strcpy(new_email->body, body);
    email_list = realloc(email_list, sizeof(struct email) * ++email_count);
    email_list[email_count-1] = *new_email;
}

int main(int argc, char *argv[]) {
    char input_buffer[MAX_LINE_LENGTH];
    char *from, *subject, *body;
    FILE *input_file;
    int email_index;

    email_list = (struct email*)malloc(sizeof(struct email));
    email_count = 0;

    if(argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if(input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while(fgets(input_buffer, MAX_LINE_LENGTH, input_file)!= NULL) {
        from = strtok(input_buffer, "@");
        subject = strtok(NULL, ":");
        body = strtok(NULL, "\n");

        if(from == NULL || subject == NULL || body == NULL) {
            printf("Invalid email format.\n");
            continue;
        }

        add_email(from, subject, body);
    }

    fclose(input_file);

    printf("Email Count: %d\n", email_count);

    for(email_index = 0; email_index < email_count; email_index++) {
        printf("From: %s\nSubject: %s\nBody:\n%s\n\n", email_list[email_index].from, email_list[email_index].subject, email_list[email_index].body);
    }

    return 0;
}