//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to add a new email address to the mailing list
void add_email(char* email) {
    char* new_email = (char*)malloc(strlen(email) + 1);
    strcpy(new_email, email);

    // Open the mailing list file for appending
    FILE* mailing_list = fopen("mailing_list.txt", "a");
    if (mailing_list == NULL) {
        perror("Error opening mailing list file");
        exit(EXIT_FAILURE);
    }

    // Write the new email address to the file
    fprintf(mailing_list, "%s\n", new_email);

    // Close the mailing list file
    fclose(mailing_list);

    // Print a success message
    printf("Email address '%s' added to the mailing list.\n", email);

    // Free the memory allocated for the new email address
    free(new_email);
}

// Function to remove an email address from the mailing list
void remove_email(char* email) {
    char* file_content = (char*)malloc(10000);
    char* current_email = NULL;

    // Open the mailing list file for reading
    FILE* mailing_list = fopen("mailing_list.txt", "r");
    if (mailing_list == NULL) {
        perror("Error opening mailing list file");
        exit(EXIT_FAILURE);
    }

    // Read the contents of the file into memory
    while (fgets(file_content, 10000, mailing_list)!= NULL) {
        if (strcmp(file_content, "") == 0) {
            continue;
        }

        // Check if the current email matches the email to be removed
        if (strstr(file_content, email)!= NULL) {
            current_email = strdup(file_content);
        }
    }

    // Close the mailing list file
    fclose(mailing_list);

    // Print a success message if the email was found and removed
    if (current_email!= NULL) {
        printf("Email address '%s' removed from the mailing list.\n", email);

        // Free the memory allocated for the current email address
        free(current_email);
    } else {
        printf("Email address '%s' not found in the mailing list.\n", email);
    }
}

// Function to display the contents of the mailing list
void display_list() {
    char* file_content = (char*)malloc(10000);

    // Open the mailing list file for reading
    FILE* mailing_list = fopen("mailing_list.txt", "r");
    if (mailing_list == NULL) {
        perror("Error opening mailing list file");
        exit(EXIT_FAILURE);
    }

    // Read the contents of the file into memory
    while (fgets(file_content, 10000, mailing_list)!= NULL) {
        if (strcmp(file_content, "") == 0) {
            continue;
        }

        // Print the email address to the console
        printf("%s\n", file_content);
    }

    // Close the mailing list file
    fclose(mailing_list);

    // Free the memory allocated for the file content
    free(file_content);
}

int main() {
    // Add some email addresses to the mailing list
    add_email("example1@example.com");
    add_email("example2@example.com");
    add_email("example3@example.com");

    // Display the contents of the mailing list
    display_list();

    // Remove an email address from the mailing list
    remove_email("example2@example.com");

    // Display the contents of the mailing list again
    display_list();

    return 0;
}