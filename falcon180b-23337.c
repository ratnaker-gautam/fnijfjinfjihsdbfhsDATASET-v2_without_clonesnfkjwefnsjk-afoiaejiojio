//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Email;

int main() {
    int num_emails = 0;
    Email emails[MAX_EMAILS];

    FILE *input_file = fopen("emails.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[1000];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        Email email;
        strcpy(email.name, "");
        strcpy(email.email, "");

        char *token = strtok(line, ",");
        if (token!= NULL) {
            strcpy(email.name, token);
        }

        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(email.email, token);
        }

        if (strlen(email.name) > 0 && strlen(email.email) > 0) {
            emails[num_emails] = email;
            num_emails++;
        }
    }

    fclose(input_file);

    if (num_emails == 0) {
        printf("No emails found in input file.\n");
        return 1;
    }

    char output_file_name[50];
    sprintf(output_file_name, "emails_sorted_%d.txt", num_emails);
    FILE *output_file = fopen(output_file_name, "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    for (int i = 0; i < num_emails; i++) {
        Email email = emails[i];
        fprintf(output_file, "%s,%s\n", email.name, email.email);
    }

    fclose(output_file);

    printf("Emails sorted successfully.\n");
    return 0;
}