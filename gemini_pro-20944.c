//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The cyberpunk aesthetic is all about neon and chrome, so let's use some bright colors for our output.
#define ANSI_RED "\x1b[31m"
#define ANSI_GREEN "\x1b[32m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_BLUE "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CYAN "\x1b[36m"
#define ANSI_WHITE "\x1b[37m"
#define ANSI_RESET "\x1b[0m"

// Let's create a struct to represent a mailing list subscriber.
typedef struct subscriber {
    char *name;
    char *email;
} subscriber_t;

// And a struct to represent the mailing list itself.
typedef struct mailing_list {
    char *name;
    int num_subscribers;
    subscriber_t **subscribers;
} mailing_list_t;

// Create a new mailing list.
mailing_list_t *create_mailing_list(char *name) {
    mailing_list_t *list = malloc(sizeof(mailing_list_t));
    list->name = name;
    list->num_subscribers = 0;
    list->subscribers = NULL;
    return list;
}

// Add a subscriber to a mailing list.
void add_subscriber(mailing_list_t *list, char *name, char *email) {
    list->subscribers = realloc(list->subscribers, (list->num_subscribers + 1) * sizeof(subscriber_t *));
    list->subscribers[list->num_subscribers] = malloc(sizeof(subscriber_t));
    list->subscribers[list->num_subscribers]->name = name;
    list->subscribers[list->num_subscribers]->email = email;
    list->num_subscribers++;
}

// Remove a subscriber from a mailing list.
void remove_subscriber(mailing_list_t *list, char *name) {
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i]->name, name) == 0) {
            free(list->subscribers[i]->name);
            free(list->subscribers[i]->email);
            free(list->subscribers[i]);
            for (int j = i + 1; j < list->num_subscribers; j++) {
                list->subscribers[j - 1] = list->subscribers[j];
            }
            list->num_subscribers--;
            break;
        }
    }
}

// Send an email to all subscribers on a mailing list.
void send_email(mailing_list_t *list, char *subject, char *body) {
    for (int i = 0; i < list->num_subscribers; i++) {
        printf(ANSI_YELLOW "Sending email to %s <%s>\n" ANSI_RESET, list->subscribers[i]->name, list->subscribers[i]->email);
        printf(ANSI_CYAN "Subject: %s\n" ANSI_RESET, subject);
        printf(ANSI_MAGENTA "Body: %s\n" ANSI_RESET, body);
    }
}

// Print the details of a mailing list.
void print_mailing_list(mailing_list_t *list) {
    printf(ANSI_GREEN "Mailing list: %s\n" ANSI_RESET, list->name);
    printf(ANSI_BLUE "Number of subscribers: %d\n" ANSI_RESET, list->num_subscribers);
    for (int i = 0; i < list->num_subscribers; i++) {
        printf(ANSI_WHITE "Subscriber %d: %s <%s>\n" ANSI_RESET, i + 1, list->subscribers[i]->name, list->subscribers[i]->email);
    }
}

// Free the memory allocated for a mailing list.
void free_mailing_list(mailing_list_t *list) {
    for (int i = 0; i < list->num_subscribers; i++) {
        free(list->subscribers[i]->name);
        free(list->subscribers[i]->email);
        free(list->subscribers[i]);
    }
    free(list->subscribers);
    free(list->name);
    free(list);
}

// The main function.
int main(int argc, char **argv) {
    // Create a new mailing list.
    mailing_list_t *list = create_mailing_list("My Mailing List");

    // Add some subscribers to the mailing list.
    add_subscriber(list, "Alice", "alice@example.com");
    add_subscriber(list, "Bob", "bob@example.com");
    add_subscriber(list, "Carol", "carol@example.com");

    // Print the details of the mailing list.
    print_mailing_list(list);

    // Send an email to all subscribers on the mailing list.
    send_email(list, "Subject", "Body");

    // Remove a subscriber from the mailing list.
    remove_subscriber(list, "Bob");

    // Print the details of the mailing list again.
    print_mailing_list(list);

    // Free the memory allocated for the mailing list.
    free_mailing_list(list);

    return 0;
}