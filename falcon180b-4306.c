//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define DELIMITER '\t'

typedef struct {
    char from[MAX_LINE];
    char to[MAX_LINE];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} email_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    email_t email;
    char line[MAX_LINE];
    char *token;
    int in_header = 1;
    int in_body = 0;
    int body_length = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE, input_file)!= NULL) {
        if (in_header) {
            if (strlen(line) == 0 || line[0] == '\r' || line[0] == '\n') {
                in_header = 0;
                in_body = 1;
            } else {
                token = strtok(line, DELIMITER);
                if (token!= NULL) {
                    if (strcmp(token, "From") == 0) {
                        strcpy(email.from, line);
                    } else if (strcmp(token, "To") == 0) {
                        strcpy(email.to, line);
                    } else if (strcmp(token, "Subject") == 0) {
                        strcpy(email.subject, line);
                    }
                }
            }
        } else {
            if (body_length >= MAX_BODY_LENGTH) {
                printf("Body exceeds maximum length.\n");
                fclose(input_file);
                return 1;
            }
            strcat(email.body, line);
            body_length += strlen(line);
        }
    }

    fclose(input_file);

    printf("From: %s\n", email.from);
    printf("To: %s\n", email.to);
    printf("Subject: %s\n", email.subject);
    printf("Body:\n%s", email.body);

    return 0;
}