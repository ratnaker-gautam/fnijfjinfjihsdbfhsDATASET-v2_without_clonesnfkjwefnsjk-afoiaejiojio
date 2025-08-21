//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 143
#define HOST "mail.server.com"

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, HOST, &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return EXIT_FAILURE;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the LOGIN command
  char buf[1024];
  snprintf(buf, sizeof(buf), "LOGIN username password\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  bzero(buf, sizeof(buf));
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the login was successful
  if (strncmp(buf, "+OK", 3) != 0) {
    printf("Login failed: %s\n", buf);
    return EXIT_FAILURE;
  }

  // Send the LIST command
  snprintf(buf, sizeof(buf), "LIST \"\"\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  bzero(buf, sizeof(buf));
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Parse the response and print the list of mailboxes
  char *ptr = buf;
  while (*ptr != '\0') {
    if (strncmp(ptr, "OK", 2) == 0) {
      ptr += 2;
      while (*ptr != '\r' && *ptr != '\n') {
        putchar(*ptr++);
      }
      putchar('\n');
      break;
    } else if (strncmp(ptr, "NO", 2) == 0) {
      printf("No mailboxes found.\n");
      break;
    } else {
      // Skip over the error message
      while (*ptr != '\r' && *ptr != '\n') {
        ptr++;
      }
      ptr += 2;
    }
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}