//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
  // Check if the user provided a hostname.
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the POP3 server.
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Receive the welcome message from the POP3 server.
  char buf[1024];
  int bytes_received = recv(sockfd, buf, sizeof(buf), 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the USER command to the POP3 server.
  sprintf(buf, "USER %s\r\n", "username");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the POP3 server.
  bytes_received = recv(sockfd, buf, sizeof(buf), 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the PASS command to the POP3 server.
  sprintf(buf, "PASS %s\r\n", "password");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the POP3 server.
  bytes_received = recv(sockfd, buf, sizeof(buf), 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the LIST command to the POP3 server.
  if (send(sockfd, "LIST\r\n", 6, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the POP3 server.
  bytes_received = recv(sockfd, buf, sizeof(buf), 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the RETR command to the POP3 server.
  if (send(sockfd, "RETR 1\r\n", 9, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the POP3 server.
  bytes_received = recv(sockfd, buf, sizeof(buf), 0);
  if (bytes_received == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the QUIT command to the POP3 server.
  if (send(sockfd, "QUIT\r\n", 6, 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}