//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_BODY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY];
    contact recipients[100];
    int num_recipients;
} email;

int main() {
    FILE* fp;
    char line[MAX_NAME_LEN];
    contact contacts[100];
    int num_contacts = 0;
    email email_template;
    int choice;

    fp = fopen("contacts.txt", "r");

    if(fp == NULL) {
        printf("Error: Unable to open contacts file.\n");
        exit(1);
    }

    while(fgets(line, MAX_NAME_LEN, fp)!= NULL) {
        strtok(line, ",");
        strcpy(contacts[num_contacts].name, line);
        strtok(NULL, ",");
        strcpy(contacts[num_contacts].email, line);
        num_contacts++;
    }

    fclose(fp);

    while(1) {
        printf("1. Compose Email\n2. Send Email\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Subject:\n");
                scanf("%s", email_template.subject);
                printf("Enter Body:\n");
                scanf("%s", email_template.body);
                printf("Enter Recipient Email(s):\n");
                scanf("%s", email_template.recipients[0].email);
                email_template.num_recipients = 1;
                break;
            case 2:
                for(int i=0; i<email_template.num_recipients; i++) {
                    for(int j=0; j<num_contacts; j++) {
                        if(strcmp(email_template.recipients[i].email, contacts[j].email) == 0) {
                            printf("Sending email to %s...\n", contacts[j].name);
                            printf("Subject: %s\n", email_template.subject);
                            printf("Body:\n%s", email_template.body);
                            break;
                        }
                    }
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}