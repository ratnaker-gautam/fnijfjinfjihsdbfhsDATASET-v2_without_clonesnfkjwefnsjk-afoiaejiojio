//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

// Struct to hold email and name information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} email_t;

// Function prototypes
int compare_emails(const void *a, const void *b);
void sort_emails(email_t emails[], int num_emails);
void print_emails(email_t emails[], int num_emails);

// Main function
int main() {
    email_t emails[MAX_EMAILS];
    int num_emails = 0;

    // Prompt user for input
    printf("Enter emails in the format 'name@example.com'\n");
    while (num_emails < MAX_EMAILS && fgets(emails[num_emails].email, MAX_EMAIL_LENGTH, stdin)!= NULL) {
        strcpy(emails[num_emails].name, emails[num_emails].email);
        emails[num_emails].name[strcspn(emails[num_emails].name, "@")] = '\0';
        num_emails++;
    }

    // Sort emails alphabetically by name
    sort_emails(emails, num_emails);

    // Print sorted list of emails
    printf("Sorted list of emails:\n");
    print_emails(emails, num_emails);

    return 0;
}

// Function to compare two emails alphabetically by name
int compare_emails(const void *a, const void *b) {
    email_t email_a = *((email_t *)a);
    email_t email_b = *((email_t *)b);

    return strcmp(email_a.name, email_b.name);
}

// Function to sort a list of emails alphabetically by name
void sort_emails(email_t emails[], int num_emails) {
    qsort(emails, num_emails, sizeof(email_t), compare_emails);
}

// Function to print a list of emails
void print_emails(email_t emails[], int num_emails) {
    for (int i = 0; i < num_emails; i++) {
        printf("%s <%s>\n", emails[i].name, emails[i].email);
    }
}