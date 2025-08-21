//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the SMTP port
#define SMTP_PORT 25

// Define the maximum size of the email message
#define MAX_EMAIL_SIZE 1024

// Create a socket for sending the email
int create_socket() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the server address and port
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr("localhost");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  return sockfd;
}

// Send the email message
void send_email(int sockfd, char *from, char *to, char *subject, char *message) {
  // Create the email message
  char email[MAX_EMAIL_SIZE];
  sprintf(email, "From: %s\nTo: %s\nSubject: %s\n\n%s", from, to, subject, message);

  // Send the email message
  if (send(sockfd, email, strlen(email), 0) == -1) {
    perror("send");
    exit(1);
  }
}

// Close the socket
void close_socket(int sockfd) {
  close(sockfd);
}

// Main function
int main() {
  // Create a socket
  int sockfd = create_socket();

  // Send the email message
  send_email(sockfd, "from@example.com", "to@example.com", "Hello world", "This is a test email.");

  // Close the socket
  close_socket(sockfd);

  return 0;
}