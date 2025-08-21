//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of a subscriber's email address
#define MAX_EMAIL_LENGTH 100

// Define the maximum length of a message
#define MAX_MESSAGE_LENGTH 1000

// Define the structure of a subscriber
typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} subscriber;

// Define the structure of a message
typedef struct message {
    char subject[MAX_MESSAGE_LENGTH];
    char body[MAX_MESSAGE_LENGTH];
} message;

// Define the structure of the mailing list
typedef struct mailing_list {
    subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
    message messages[MAX_MESSAGE_LENGTH];
    int num_messages;
} mailing_list;

// Define the command-line interface (CLI) commands
enum cli_command {
    CLI_COMMAND_ADD_SUBSCRIBER,
    CLI_COMMAND_REMOVE_SUBSCRIBER,
    CLI_COMMAND_SEND_MESSAGE,
    CLI_COMMAND_LIST_SUBSCRIBERS,
    CLI_COMMAND_LIST_MESSAGES,
    CLI_COMMAND_EXIT
};

// Define the CLI command strings
const char *cli_command_strings[] = {
    "add",
    "remove",
    "send",
    "list-subscribers",
    "list-messages",
    "exit"
};

// Define the CLI command descriptions
const char *cli_command_descriptions[] = {
    "Add a new subscriber to the mailing list",
    "Remove an existing subscriber from the mailing list",
    "Send a message to all subscribers on the mailing list",
    "List all subscribers on the mailing list",
    "List all messages sent to the mailing list so far",
    "Exit the mailing list manager"
};

// Function to print the CLI usage information
void print_usage() {
    printf("Usage: mailing_list_manager [command] [arguments]\n");
    printf("\n");
    printf("Commands:\n");
    for (int i = 0; i < CLI_COMMAND_EXIT; i++) {
        printf("    %s: %s\n", cli_command_strings[i], cli_command_descriptions[i]);
    }
    printf("\n");
}

// Function to add a new subscriber to the mailing list
void add_subscriber(mailing_list *mailing_list, char *email) {
    // Check if the subscriber is already on the mailing list
    for (int i = 0; i < mailing_list->num_subscribers; i++) {
        if (strcmp(mailing_list->subscribers[i].email, email) == 0) {
            printf("Error: Subscriber %s is already on the mailing list\n", email);
            return;
        }
    }

    // Add the new subscriber to the mailing list
    mailing_list->subscribers[mailing_list->num_subscribers].subscribed = 1;
    strcpy(mailing_list->subscribers[mailing_list->num_subscribers].email, email);
    mailing_list->num_subscribers++;

    printf("Subscriber %s added to the mailing list\n", email);
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(mailing_list *mailing_list, char *email) {
    // Check if the subscriber is on the mailing list
    int subscriber_index = -1;
    for (int i = 0; i < mailing_list->num_subscribers; i++) {
        if (strcmp(mailing_list->subscribers[i].email, email) == 0) {
            subscriber_index = i;
            break;
        }
    }

    // If the subscriber is not on the mailing list, print an error message
    if (subscriber_index == -1) {
        printf("Error: Subscriber %s is not on the mailing list\n", email);
        return;
    }

    // Remove the subscriber from the mailing list
    for (int i = subscriber_index; i < mailing_list->num_subscribers - 1; i++) {
        mailing_list->subscribers[i] = mailing_list->subscribers[i + 1];
    }

    mailing_list->num_subscribers--;

    printf("Subscriber %s removed from the mailing list\n", email);
}

// Function to send a message to all subscribers on the mailing list
void send_message(mailing_list *mailing_list, char *subject, char *body) {
    // Create a new message
    message message;
    strcpy(message.subject, subject);
    strcpy(message.body, body);

    // Add the message to the mailing list
    mailing_list->messages[mailing_list->num_messages] = message;
    mailing_list->num_messages++;

    // Send the message to all subscribers
    for (int i = 0; i < mailing_list->num_subscribers; i++) {
        if (mailing_list->subscribers[i].subscribed) {
            printf("Sent message to %s\n", mailing_list->subscribers[i].email);
        }
    }

    printf("Message sent to all subscribers\n");
}

// Function to list all subscribers on the mailing list
void list_subscribers(mailing_list *mailing_list) {
    printf("Subscribers:\n");
    for (int i = 0; i < mailing_list->num_subscribers; i++) {
        printf("    %s\n", mailing_list->subscribers[i].email);
    }
}

// Function to list all messages sent to the mailing list so far
void list_messages(mailing_list *mailing_list) {
    printf("Messages:\n");
    for (int i = 0; i < mailing_list->num_messages; i++) {
        printf("    %s: %s\n", mailing_list->messages[i].subject, mailing_list->messages[i].body);
    }
}

// Function to handle the CLI
void handle_cli(mailing_list *mailing_list) {
    char input[100];
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Parse the input
        char *command = strtok(input, " ");
        char *arguments = strtok(NULL, "\n");

        // Check if the command is valid
        int command_index = -1;
        for (int i = 0; i < CLI_COMMAND_EXIT; i++) {
            if (strcmp(command, cli_command_strings[i]) == 0) {
                command_index = i;
                break;
            }
        }

        // If the command is not valid, print an error message
        if (command_index == -1) {
            printf("Error: Invalid command %s\n", command);
            continue;
        }

        // Handle the command
        switch (command_index) {
            case CLI_COMMAND_ADD_SUBSCRIBER:
                add_subscriber(mailing_list, arguments);
                break;

            case CLI_COMMAND_REMOVE_SUBSCRIBER:
                remove_subscriber(mailing_list, arguments);
                break;

            case CLI_COMMAND_SEND_MESSAGE:
                send_message(mailing_list, arguments, strtok(NULL, "\n"));
                break;

            case CLI_COMMAND_LIST_SUBSCRIBERS:
                list_subscribers(mailing_list);
                break;

            case CLI_COMMAND_LIST_MESSAGES:
                list_messages(mailing_list);
                break;

            case CLI_COMMAND_EXIT:
                exit(0);
                break;
        }
    }
}

int main() {
    // Create a new mailing list
    mailing_list mailing_list;
    mailing_list.num_subscribers = 0;
    mailing_list.num_messages = 0;

    // Handle the CLI
    handle_cli(&mailing_list);

    return 0;
}