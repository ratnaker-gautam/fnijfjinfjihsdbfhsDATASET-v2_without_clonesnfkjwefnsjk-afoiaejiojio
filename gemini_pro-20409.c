//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define IMAP_PORT 143

int main(int argc, char **argv) {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[4096];

  if (argc < 3) {
    fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
    exit(1);
  }

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(IMAP_PORT);
  serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send the login command
  sprintf(buffer, "LOGIN %s %s\r\n", argv[2], argv[3]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("read");
    exit(1);
  }
  buffer[n] = '\0';

  // Check the server's response
  if (strncmp(buffer, "+OK LOGIN completed", 19) != 0) {
    fprintf(stderr, "Login failed: %s\n", buffer);
    exit(1);
  }

  // Send the list command
  strcpy(buffer, "LIST \"\"\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("read");
    exit(1);
  }
  buffer[n] = '\0';

  // Check the server's response
  if (strncmp(buffer, "+OK LIST completed", 17) != 0) {
    fprintf(stderr, "LIST failed: %s\n", buffer);
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send the logout command
  strcpy(buffer, "LOGOUT\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer) - 1);
  if (n < 0) {
    perror("read");
    exit(1);
  }
  buffer[n] = '\0';

  // Check the server's response
  if (strncmp(buffer, "+OK LOGOUT completed", 20) != 0) {
    fprintf(stderr, "LOGOUT failed: %s\n", buffer);
    exit(1);
  }

  // Close the socket
  close(sockfd);

  return 0;
}