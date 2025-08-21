//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAILS_PER_PERSON 10
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char emails[MAX_EMAILS_PER_PERSON][MAX_NAME_LEN];
    int num_emails;
} Person;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} Email;

void add_person(Person *people, int num_people, char name[], char email[]) {
    int i;
    for (i = 0; i < num_people; i++) {
        if (strcmp(people[i].name, name) == 0) {
            strcpy(people[i].emails[people[i].num_emails], email);
            people[i].num_emails++;
            return;
        }
    }
    strcpy(people[num_people].name, name);
    strcpy(people[num_people].emails[0], email);
    people[num_people].num_emails = 1;
    num_people++;
}

void send_email(Person people[], int num_people, char subject[], char body[]) {
    int i, j;
    for (i = 0; i < num_people; i++) {
        for (j = 0; j < people[i].num_emails; j++) {
            printf("Sending email to %s (%s)\n", people[i].emails[j], people[i].name);
        }
    }
}

int main() {
    Person people[100];
    int num_people = 0;
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strcmp(input, "add_person") == 0) {
            fgets(input, sizeof(input), stdin);
            char name[MAX_NAME_LEN];
            strcpy(name, input);
            fgets(input, sizeof(input), stdin);
            char email[MAX_NAME_LEN];
            strcpy(email, input);
            add_person(people, num_people, name, email);
        } else if (strcmp(input, "send_email") == 0) {
            fgets(input, sizeof(input), stdin);
            char subject[MAX_SUBJECT_LEN];
            strcpy(subject, input);
            fgets(input, sizeof(input), stdin);
            char body[MAX_BODY_LEN];
            strcpy(body, input);
            send_email(people, num_people, subject, body);
        }
    }
    return 0;
}