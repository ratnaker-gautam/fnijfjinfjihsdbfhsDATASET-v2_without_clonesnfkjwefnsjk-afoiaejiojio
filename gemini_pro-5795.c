//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main() {
  // Create a socket for communication with the POP3 server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Specify the POP3 server address and port
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the POP3 server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the USER command to the server
  char buf[1024];
  sprintf(buf, "USER username\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response indicates a successful login
  if (strncmp(buf, "+OK", 3) != 0) {
    printf("Login failed: %s", buf);
    return EXIT_FAILURE;
  }

  // Send the PASS command to the server
  sprintf(buf, "PASS password\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response indicates a successful login
  if (strncmp(buf, "+OK", 3) != 0) {
    printf("Login failed: %s", buf);
    return EXIT_FAILURE;
  }

  // Send the LIST command to the server
  sprintf(buf, "LIST\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the server
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Parse the response to get the list of emails
  char *emails[100];
  int num_emails = 0;
  char *ptr = buf;
  while ((ptr = strstr(ptr, "\r\n")) != NULL) {
    *ptr = '\0';
    if (strncmp(ptr - 3, "OK", 2) == 0) {
      break;
    }
    emails[num_emails++] = ptr - 3;
    ptr++;
  }

  // Print the list of emails
  for (int i = 0; i < num_emails; i++) {
    printf("Email %d: %s\n", i + 1, emails[i]);
  }

  // Send the QUIT command to the server
  sprintf(buf, "QUIT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}