//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

// Define the maximum size of the email message
#define MAX_EMAIL_SIZE 1024

// Define the maximum number of recipients
#define MAX_RECIPIENTS 10

// Define the maximum length of a recipient's email address
#define MAX_EMAIL_ADDRESS_LENGTH 256

// Define the SMTP port
#define SMTP_PORT 25

// Define the SMTP server
#define SMTP_SERVER "smtp.example.com"

// Create a socket
int create_socket() {
  int sockfd;
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  return sockfd;
}

// Connect to the SMTP server
void connect_to_server(int sockfd) {
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SMTP_SERVER);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }
}

// Send an email message
void send_email(int sockfd, char *from, char *to, char *subject, char *message) {
  // Create the email message
  char email_message[MAX_EMAIL_SIZE];
  sprintf(email_message, "From: %s\nTo: %s\nSubject: %s\n\n%s", from, to, subject, message);

  // Send the email message
  if (send(sockfd, email_message, strlen(email_message), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }
}

// Close the socket
void close_socket(int sockfd) {
  if (close(sockfd) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has provided the required arguments
  if (argc != 5) {
    printf("Usage: %s from to subject message\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Get the email address of the sender
  char *from = argv[1];

  // Get the email address of the recipient
  char *to = argv[2];

  // Get the subject of the email
  char *subject = argv[3];

  // Get the message of the email
  char *message = argv[4];

  // Create a socket
  int sockfd = create_socket();

  // Connect to the SMTP server
  connect_to_server(sockfd);

  // Send the email message
  send_email(sockfd, from, to, subject, message);

  // Close the socket
  close_socket(sockfd);

  return 0;
}