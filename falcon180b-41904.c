//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAILS_PER_PERSON 5

typedef struct {
    char name[MAX_NAME_LEN];
    int num_emails;
    char emails[MAX_EMAILS_PER_PERSON][MAX_NAME_LEN];
} Person;

void add_person(Person *people, int num_people, char *name, char *email) {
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

void print_people(Person *people, int num_people) {
    int i, j;
    for (i = 0; i < num_people; i++) {
        printf("Name: %s\n", people[i].name);
        printf("Emails:\n");
        for (j = 0; j < people[i].num_emails; j++) {
            printf("\t%s\n", people[i].emails[j]);
        }
        printf("\n");
    }
}

int main() {
    Person people[100];
    int num_people = 0;

    add_person(people, num_people, "John Doe", "john.doe@example.com");
    add_person(people, num_people, "Jane Doe", "jane.doe@example.com");
    add_person(people, num_people, "John Doe", "john.doe@gmail.com");

    print_people(people, num_people);

    return 0;
}