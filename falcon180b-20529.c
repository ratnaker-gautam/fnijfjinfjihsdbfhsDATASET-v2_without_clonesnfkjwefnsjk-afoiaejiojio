//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECIPIENTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Recipient;

void add_recipient(Recipient *list, int count, char *name, char *email) {
    if (count >= MAX_RECIPIENTS) {
        printf("Error: Maximum number of recipients reached.\n");
        exit(1);
    }

    strcpy(list[count].name, name);
    strcpy(list[count].email, email);

    count++;
}

void remove_recipient(Recipient *list, int count, char *email) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(list[i].email, email) == 0) {
            strcpy(list[i].name, "");
            strcpy(list[i].email, "");
            count--;
        }
    }
}

void print_recipients(Recipient *list, int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (list[i].name[0]!= '\0') {
            printf("%s <%s>\n", list[i].name, list[i].email);
        }
    }
}

int main() {
    Recipient list[MAX_RECIPIENTS];
    int count = 0;

    add_recipient(list, count, "John Doe", "john.doe@example.com");
    add_recipient(list, count, "Jane Doe", "jane.doe@example.com");

    print_recipients(list, count);

    remove_recipient(list, count, "john.doe@example.com");

    print_recipients(list, count);

    return 0;
}