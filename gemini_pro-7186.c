//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_EMAILS 100

// Some example emails
static const char *emails[] = {
    "john.doe@example.com",
    "jane.doe@example.com",
    "peter.parker@example.com",
    "mary.jane@example.com",
    "bruce.wayne@example.com"
};

// Print the contents of the email list
void print_list(const char *list[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s\n", list[i]);
    }
}

bool add_email(char *list[], int *size, const char *email) {
    // Check for duplicates
    for (int i = 0; i < *size; i++) {
        if (strcmp(list[i], email) == 0) {
            return false;
        }
    }

    // Add the email to the list
    list[*size] = strdup(email);
    (*size)++;
    return true;
}

bool remove_email(char *list[], int *size, const char *email) {
    // Find the email in the list
    int index = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(list[i], email) == 0) {
            index = i;
            break;
        }
    }

    // If the email was not found, return false
    if (index == -1) {
        return false;
    }

    // Remove the email from the list
    free(list[index]);
    for (int i = index + 1; i < *size; i++) {
        list[i - 1] = list[i];
    }
    (*size)--;
    return true;
}

int main(void) {
    // Create a new email list
    char *list[MAX_EMAILS];
    int size = 0;

    // Add some example emails to the list
    for (int i = 0; i < 5; i++) {
        add_email(list, &size, emails[i]);
    }

    // Print the contents of the list
    printf("Current email list:\n");
    print_list(list, size);

    // Add a new email to the list
    const char *new_email = "clark.kent@example.com";
    if (add_email(list, &size, new_email)) {
        printf("Added %s to the list.\n", new_email);
    } else {
        printf("Failed to add %s to the list.\n", new_email);
    }

    // Remove an email from the list
    const char *email_to_remove = "peter.parker@example.com";
    if (remove_email(list, &size, email_to_remove)) {
        printf("Removed %s from the list.\n", email_to_remove);
    } else {
        printf("Failed to remove %s from the list.\n", email_to_remove);
    }

    // Print the contents of the list
    printf("Updated email list:\n");
    print_list(list, size);

    // Free the memory allocated for the email list
    for (int i = 0; i < size; i++) {
        free(list[i]);
    }

    return 0;
}