//Falcon-180B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    time_t timestamp;
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void read_emails_from_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }

    char line[MAX_BODY_LENGTH];
    Email email;

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }

        strncpy(email.subject, line + i, MAX_SUBJECT_LENGTH);
        email.subject[MAX_SUBJECT_LENGTH - 1] = '\0';

        i += strlen(email.subject) + 1; // +1 for space after subject

        strncpy(email.body, line + i, MAX_BODY_LENGTH);
        email.body[MAX_BODY_LENGTH - 1] = '\0';

        emails[num_emails++] = email;
    }

    fclose(file);
}

void print_emails() {
    printf("Subject\tBody\tTimestamp\n");
    for (int i = 0; i < num_emails; i++) {
        printf("%-20s", emails[i].subject);
        printf("\t%s\t", emails[i].body);
        printf("%s\n", ctime(&emails[i].timestamp));
    }
}

int main() {
    read_emails_from_file("emails.txt");
    print_emails();

    return 0;
}