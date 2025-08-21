//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: unmistakable
// Elegant Email List Manager in C

#include <stdio.h>
#include <stdlib.h>

// Node for linked list
typedef struct node {
  char *email;
  struct node *next;
} Node;

// Head of mailing list
Node *head = NULL;

// Add email to mailing list
void add_email(char *email) {
  Node *new_node = (Node *)malloc(sizeof(Node)); // Allocate memory for the new node
  new_node->email = (char *)malloc(strlen(email) + 1); // Allocate memory for the email address
  strcpy(new_node->email, email); // Copy email address into the node
  new_node->next = head; // Make the new node the head of the list
  head = new_node; // Update the head of the list
}

// Remove email from mailing list
void remove_email(char *email) {
  Node *current = head;
  Node *previous = NULL;
  while (current != NULL) {
    if (strcmp(current->email, email) == 0) {
      if (previous == NULL) {
        head = current->next; // If removing the head of the list, update the head
      } else {
        previous->next = current->next; // If removing a node in the middle or end of the list, update the previous node's next pointer
      }
      free(current->email); // Free the memory allocated for the email address
      free(current); // Free the memory allocated for the node
      return;
    }
    previous = current;
    current = current->next;
  }
  printf("Email not found in mailing list.\n"); // If email not found, print a message
}

// Send email to all recipients on mailing list
void send_email(char *subject, char *message) {
  Node *current = head;
  while (current != NULL) {
    // Send email to current email address using your preferred method
    printf("Sending email to %s\n", current->email);
    current = current->next;
  }
}

// Print all emails in mailing list
void print_mailing_list() {
  Node *current = head;
  while (current != NULL) {
    printf("%s\n", current->email);
    current = current->next;
  }
}

// Main function
int main() {
  char choice, email[50];

  // Seed the mailing list with some sample emails
  add_email("example1@domain.com");
  add_email("example2@domain.com");
  add_email("example3@domain.com");

  while (1) {
    // Display menu options
    printf("\nMailing List Manager\n");
    printf("--------------------\n");
    printf("1. Add Email\n");
    printf("2. Remove Email\n");
    printf("3. Send Email\n");
    printf("4. Print Mailing List\n");
    printf("5. Exit\n");
    printf("Enter your choice (1-5): ");

    scanf(" %c", &choice); // Read user input

    switch (choice) {
      case '1':
        printf("Enter email address: ");
        scanf(" %s", email);
        add_email(email);
        break;
      case '2':
        printf("Enter email address to remove: ");
        scanf(" %s", email);
        remove_email(email);
        break;
      case '3':
        printf("Enter subject: ");
        scanf(" %s", email);
        printf("Enter message: ");
        getchar(); // Clear the newline character from the input buffer
        fgets(email, 256, stdin); // Read the message from the user
        send_email(email, email);
        break;
      case '4':
        printf("Mailing List:\n");
        print_mailing_list();
        break;
      case '5':
        exit(0); // Exit the program
      default:
        printf("Invalid choice. Please enter a number between 1 and 5.\n");
    }
  }

  return 0;
}