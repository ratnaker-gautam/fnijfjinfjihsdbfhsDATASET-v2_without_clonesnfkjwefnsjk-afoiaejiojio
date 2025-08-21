//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: creative
// Welcome to the IMAP Adventure!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Our fearless IMAP client
int main() {
  // Set up our destination: the IMAP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET; // IPv4
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost
  server_addr.sin_port = htons(143); // IMAP port

  // Establish a connection with the server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    return -1;
  }

  // Begin the IMAP conversation
  char buffer[1024];
  int n;

  // Server should be greeting us
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Server greeting failed");
    return -1;
  }
  printf("Server: %s", buffer);

  // Let's log in
  char username[] = "username";
  char password[] = "password";
  sprintf(buffer, "A01 LOGIN %s %s\r\n", username, password);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Login failed");
    return -1;
  }
  printf("Sent: %s", buffer);

  // Check if we logged in successfully
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Login response failed");
    return -1;
  }
  printf("Server: %s", buffer);
  if (strncmp(buffer, "A01 OK LOGIN", 12) != 0) {
    printf("Login failed\n");
    return -1;
  }

  // Let's list the mailboxes
  sprintf(buffer, "A02 LIST \"\" *\r\n");
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Mailbox list failed");
    return -1;
  }
  printf("Sent: %s", buffer);

  // Get the mailbox list
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Mailbox list response failed");
    return -1;
  }
  printf("Server: %s", buffer);

  // Let's explore a mailbox
  char mailbox[] = "Inbox";
  sprintf(buffer, "A03 SELECT %s\r\n", mailbox);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Mailbox select failed");
    return -1;
  }
  printf("Sent: %s", buffer);

  // Get the mailbox status
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Mailbox status response failed");
    return -1;
  }
  printf("Server: %s", buffer);

  // Let's fetch a message
  int message_id = 1;
  sprintf(buffer, "A04 FETCH %d (BODY.PEEK[])\r\n", message_id);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Message fetch failed");
    return -1;
  }
  printf("Sent: %s", buffer);

  // Get the message
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Message response failed");
    return -1;
  }
  printf("Server: %s", buffer);

  // Time to say goodbye
  sprintf(buffer, "A05 LOGOUT\r\n");
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Logout failed");
    return -1;
  }
  printf("Sent: %s", buffer);

  // Server's farewell
  memset(buffer, 0, sizeof(buffer));
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("Logout response failed");
    return -1;
  }
  printf("Server: %s", buffer);

  // Close the connection
  close(sockfd);

  return 0;
}