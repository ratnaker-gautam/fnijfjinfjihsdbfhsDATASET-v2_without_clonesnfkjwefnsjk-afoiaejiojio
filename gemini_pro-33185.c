//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct _email {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} email;

typedef struct _mailing_list {
    email emails[MAX_EMAILS];
    int num_emails;
} mailing_list;

void init_mailing_list(mailing_list *list) {
    list->num_emails = 0;
}

void add_email(mailing_list *list, char *name, char *email) {
    if (list->num_emails < MAX_EMAILS) {
        strcpy(list->emails[list->num_emails].name, name);
        strcpy(list->emails[list->num_emails].email, email);
        list->num_emails++;
    }
}

void remove_email(mailing_list *list, char *email) {
    for (int i = 0; i < list->num_emails; i++) {
        if (strcmp(list->emails[i].email, email) == 0) {
            for (int j = i + 1; j < list->num_emails; j++) {
                list->emails[j - 1] = list->emails[j];
            }
            list->num_emails--;
            break;
        }
    }
}

void print_mailing_list(mailing_list *list) {
    for (int i = 0; i < list->num_emails; i++) {
        printf("%s: %s\n", list->emails[i].name, list->emails[i].email);
    }
}

void save_mailing_list(mailing_list *list, char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    for (int i = 0; i < list->num_emails; i++) {
        fprintf(file, "%s %s\n", list->emails[i].name, list->emails[i].email);
    }
    fclose(file);
}

void load_mailing_list(mailing_list *list, char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    while (fscanf(file, "%s %s", name, email) != EOF) {
        add_email(list, name, email);
    }
    fclose(file);
}

int main() {
    mailing_list list;
    init_mailing_list(&list);
    add_email(&list, "John Doe", "johndoe@example.com");
    add_email(&list, "Jane Doe", "janedoe@example.com");
    add_email(&list, "Bob Smith", "bobsmith@example.com");
    print_mailing_list(&list);
    remove_email(&list, "janedoe@example.com");
    print_mailing_list(&list);
    save_mailing_list(&list, "mailing_list.txt");
    load_mailing_list(&list, "mailing_list.txt");
    print_mailing_list(&list);
    return 0;
}