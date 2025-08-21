//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the maximum size of the email message
#define MAX_MESSAGE_SIZE 1024

// Define the SMTP port number
#define SMTP_PORT 25

// Define the SMTP server hostname
#define SMTP_SERVER "smtp.example.com"

// Define the email sender's address
#define SENDER_ADDRESS "sender@example.com"

// Define the email recipient's address
#define RECIPIENT_ADDRESS "recipient@example.com"

// Define the email subject
#define SUBJECT "Test email"

// Define the email body
#define BODY "This is a test email."

int main() {
  // Create a socket for the SMTP connection
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the SMTP server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SMTP_SERVER);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the HELO command
  char buffer[MAX_MESSAGE_SIZE];
  sprintf(buffer, "HELO %s\r\n", SMTP_SERVER);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the MAIL FROM command
  sprintf(buffer, "MAIL FROM:<%s>\r\n", SENDER_ADDRESS);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the RCPT TO command
  sprintf(buffer, "RCPT TO:<%s>\r\n", RECIPIENT_ADDRESS);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the DATA command
  if (send(sockfd, "DATA\r\n", 5, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the email headers
  sprintf(buffer, "From: %s\r\n", SENDER_ADDRESS);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  sprintf(buffer, "To: %s\r\n", RECIPIENT_ADDRESS);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  sprintf(buffer, "Subject: %s\r\n", SUBJECT);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the email body
  if (send(sockfd, BODY, strlen(BODY), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the end of the message
  if (send(sockfd, "\r\n.\r\n", 5, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Close the SMTP connection
  close(sockfd);

  return EXIT_SUCCESS;
}