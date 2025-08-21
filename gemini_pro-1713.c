//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// IMAP commands
#define LOGIN "LOGIN"
#define LIST "LIST"
#define SELECT "SELECT"
#define FETCH "FETCH"
#define QUIT "QUIT"

// IMAP response codes
#define OK "OK"
#define NO "NO"
#define BAD "BAD"

// Maximum buffer size
#define MAX_BUFFER_SIZE 1024

// IMAP port
#define IMAP_PORT 143

// Main function
int main(int argc, char **argv) {
  // Check if the correct number of arguments is provided
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <host> <username> <password>\n", argv[0]);
    return 1;
  }

  // Get the host, username, and password from the command line arguments
  char *host = argv[1];
  char *username = argv[2];
  char *password = argv[3];

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  // Connect to the IMAP server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(IMAP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(host);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  // Read the welcome message from the server
  char buffer[MAX_BUFFER_SIZE];
  if (read(sockfd, buffer, MAX_BUFFER_SIZE) == -1) {
    perror("read");
    return 1;
  }

  // Send the LOGIN command to the server
  sprintf(buffer, "%s %s %s\r\n", LOGIN, username, password);
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return 1;
  }

  // Read the response from the server
  if (read(sockfd, buffer, MAX_BUFFER_SIZE) == -1) {
    perror("read");
    return 1;
  }

  // Check if the login was successful
  if (strncmp(buffer, OK, 2) != 0) {
    fprintf(stderr, "Login failed: %s\n", buffer);
    return 1;
  }

  // Send the LIST command to the server
  sprintf(buffer, "%s \"\"\r\n", LIST);
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return 1;
  }

  // Read the response from the server
  if (read(sockfd, buffer, MAX_BUFFER_SIZE) == -1) {
    perror("read");
    return 1;
  }

  // Parse the response to get the list of mailboxes
  char *mailboxes = strstr(buffer, "* LIST");
  if (mailboxes == NULL) {
    fprintf(stderr, "Error parsing mailbox list: %s\n", buffer);
    return 1;
  }

  // Print the list of mailboxes
  printf("Mailboxes:\n");
  char *mailbox = strtok(mailboxes, "\r\n");
  while (mailbox != NULL) {
    printf("%s\n", mailbox);
    mailbox = strtok(NULL, "\r\n");
  }

  // Send the SELECT command to the server to select the first mailbox
  sprintf(buffer, "%s \"%s\"\r\n", SELECT, mailbox);
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return 1;
  }

  // Read the response from the server
  if (read(sockfd, buffer, MAX_BUFFER_SIZE) == -1) {
    perror("read");
    return 1;
  }

  // Check if the selection was successful
  if (strncmp(buffer, OK, 2) != 0) {
    fprintf(stderr, "Mailbox selection failed: %s\n", buffer);
    return 1;
  }

  // Send the FETCH command to the server to fetch the first message
  sprintf(buffer, "%s 1 BODY[]\r\n", FETCH);
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return 1;
  }

  // Read the response from the server
  if (read(sockfd, buffer, MAX_BUFFER_SIZE) == -1) {
    perror("read");
    return 1;
  }

  // Parse the response to get the message body
  char *message_body = strstr(buffer, "\r\n\r\n");
  if (message_body == NULL) {
    fprintf(stderr, "Error parsing message body: %s\n", buffer);
    return 1;
  }

  // Print the message body
  printf("Message body:\n%s\n", message_body);

  // Send the QUIT command to the server
  sprintf(buffer, "%s\r\n", QUIT);
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return 1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}