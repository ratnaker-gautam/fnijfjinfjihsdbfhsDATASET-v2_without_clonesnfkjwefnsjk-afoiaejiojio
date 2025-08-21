//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define MAX_BUF 1024

// A POP3 client program that connects to a POP3 server and retrieves messages.

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server-ip> <username>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the POP3 server.
  struct sockaddr_in sin;
  memset(&sin, 0, sizeof(sin));
  sin.sin_family = AF_INET;
  sin.sin_port = htons(POP3_PORT);
  sin.sin_addr.s_addr = inet_addr(argv[1]);
  if (connect(sock, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the username.
  char buf[MAX_BUF];
  sprintf(buf, "USER %s\r\n", argv[2]);
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the password.
  sprintf(buf, "PASS %s\r\n", argv[3]);
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send the STAT command.
  sprintf(buf, "STAT\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the number of messages.
  int num_messages = atoi(buf);
  printf("Number of messages: %d\n", num_messages);

  // Send the LIST command.
  sprintf(buf, "LIST\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the list of messages.
  printf("List of messages:\n");
  printf("%s", buf);

  // Send the RETR command.
  sprintf(buf, "RETR 1\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the message.
  printf("Message:\n");
  printf("%s", buf);

  // Send the QUIT command.
  sprintf(buf, "QUIT\r\n");
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Read the response.
  memset(buf, 0, MAX_BUF);
  if (recv(sock, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sock);

  return EXIT_SUCCESS;
}