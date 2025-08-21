//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 110
#define BUFFER_SIZE 1024
#define USER_AGENT "ShockedPOP3Client/0.1"

int main(int argc, char *argv[]) {
  int sockfd, connfd;
  struct sockaddr_in serv_addr;
  char buffer[BUFFER_SIZE];
  char username[256], password[256];
  char response[256];

  if (argc != 3) {
    printf("Usage: %s <hostname> <username:password>\n", argv[0]);
    return 1;
  }

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Set up the address structure
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SERVER_PORT);
  inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

  // Connect to the server
  connfd = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
  if (connfd < 0) {
    perror("Error connecting to the server");
    close(sockfd);
    return 1;
  }

  // Send the greeting
  send(connfd, USER_AGENT, strlen(USER_AGENT), 0);
  // Receive the welcome message
  recv(connfd, response, BUFFER_SIZE, 0);
  printf("Welcome, %s\n", response);

  // Username and password authentication
  strcpy(username, argv[2]);
  strtok(username, ":");
  strcpy(buffer, "USER ");
  strcat(buffer, username);
  send(connfd, buffer, strlen(buffer), 0);

  strcpy(password, argv[2]);
  strtok(NULL, ":");
  strcpy(buffer, "PASS ");
  strcat(buffer, password);
  send(connfd, buffer, strlen(buffer), 0);

  // Transfer the mail
  while (1) {
    // Receive the response
    recv(connfd, response, BUFFER_SIZE, 0);

    // Check if the end of the mail has been reached
    if (strstr(response, "+OK") && strstr(response, "End of MAIL")) {
      printf("Transfer complete.\n");
      break;
    }

    // Receive the header
    recv(connfd, buffer, BUFFER_SIZE, 0);

    // Parse the header and print the email content
    printf("%s: %s\n", strtok(buffer, ":"), strtok(NULL, ":"));
  }

  // Close the connection
  close(connfd);
  close(sockfd);

  return 0;
}