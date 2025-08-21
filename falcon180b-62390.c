//Falcon-180B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 80
#define MAX_BODY_LENGTH 1024
#define MAX_RECIPIENTS 10

typedef struct {
    char *name;
    char *email;
} recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    recipient *recipients;
} email;

void email_init(email *e) {
    e->num_recipients = 0;
    e->recipients = NULL;
    e->subject[0] = '\0';
    e->body[0] = '\0';
}

void email_add_recipient(email *e, const char *name, const char *email) {
    recipient *r = realloc(e->recipients, sizeof(recipient) * (e->num_recipients + 1));
    if (r == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    e->recipients = r;
    r[e->num_recipients].name = strdup(name);
    r[e->num_recipients].email = strdup(email);
    e->num_recipients++;
}

void email_send(email *e) {
    printf("Sending email...\n");
    printf("Subject: %s\n", e->subject);
    printf("Body:\n%s\n", e->body);
    for (int i = 0; i < e->num_recipients; i++) {
        printf("Recipient %d:\nName: %s\nEmail: %s\n", i+1, e->recipients[i].name, e->recipients[i].email);
    }
}

void email_free(email *e) {
    for (int i = 0; i < e->num_recipients; i++) {
        free(e->recipients[i].name);
        free(e->recipients[i].email);
    }
    free(e->recipients);
}

int main() {
    email e;
    email_init(&e);

    char input[1024];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, "\n");
        while (token!= NULL) {
            if (strcasecmp(token, "To:") == 0) {
                token = strtok(NULL, " ");
                while (token!= NULL && token[0]!= '\0') {
                    char *name = strtok(token, " ");
                    char *email = strtok(NULL, " ");
                    email_add_recipient(&e, name, email);
                    token = strtok(NULL, " ");
                }
            } else if (strcasecmp(token, "Subject:") == 0) {
                token = strtok(NULL, " ");
                strncpy(e.subject, token, MAX_SUBJECT_LENGTH);
            } else if (strcasecmp(token, "Body:") == 0) {
                token = strtok(NULL, " ");
                strncpy(e.body, token, MAX_BODY_LENGTH);
            }
            token = strtok(NULL, "\n");
        }
    }

    email_send(&e);
    email_free(&e);

    return 0;
}