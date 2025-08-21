//Falcon-180B DATASET v1.0 Category: Email Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE 1000
#define MAX_WORD 100
#define MAX_SUBJECT 100
#define MAX_RECIPIENT 100
#define MAX_MESSAGE 1000
#define MAX_ATTACHMENT 1000
#define MAX_ATTACHMENT_NAME 100
#define MAX_ATTACHMENT_TYPE 100

typedef struct {
    char from[MAX_LINE];
    char to[MAX_LINE];
    char subject[MAX_SUBJECT];
    char message[MAX_MESSAGE];
    char attachment_name[MAX_ATTACHMENT_NAME];
    char attachment_type[MAX_ATTACHMENT_TYPE];
} email;

void send_email(email *e) {
    printf("From: %s\n", e->from);
    printf("To: %s\n", e->to);
    printf("Subject: %s\n", e->subject);
    printf("Message:\n%s\n", e->message);
    if (!strcmp(e->attachment_type, "text")) {
        printf("Attachment:\n%s\n", e->attachment_name);
    } else if (!strcmp(e->attachment_type, "image")) {
        printf("Attachment:\n");
        FILE *f = fopen(e->attachment_name, "rb");
        if (f == NULL) {
            printf("Error: could not open attachment file.\n");
        } else {
            char c;
            while ((c = fgetc(f))!= EOF) {
                printf("%c", c);
            }
            fclose(f);
        }
    } else {
        printf("Attachment type not supported.\n");
    }
}

int main() {
    char line[MAX_LINE];
    char word[MAX_WORD];
    char recipient[MAX_RECIPIENT];
    char attachment_name[MAX_ATTACHMENT_NAME];
    char attachment_type[MAX_ATTACHMENT_TYPE];
    email e;

    printf("Enter your name:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.from, line);

    printf("Enter recipient's name:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.to, line);

    printf("Enter subject:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.subject, line);

    printf("Enter message:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.message, line);

    printf("Enter attachment name:\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.attachment_name, line);

    printf("Enter attachment type (text or image):\n");
    fgets(line, MAX_LINE, stdin);
    strcpy(e.attachment_type, line);

    send_email(&e);

    return 0;
}