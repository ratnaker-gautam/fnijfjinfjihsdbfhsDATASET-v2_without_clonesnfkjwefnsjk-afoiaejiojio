//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
/*
 * A POP3 client example program in C
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define MAX_MSG_SIZE 1024

int main(int argc, char *argv[]) {
  int sock;
  struct sockaddr_in server;
  char buffer[MAX_MSG_SIZE];
  int n;

  if (argc != 2) {
    printf("Usage: %s <server>\n", argv[0]);
    return 1;
  }

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, argv[1], &server.sin_addr);

  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect");
    return 1;
  }

  printf("Connected to %s\n", argv[1]);

  while (1) {
    printf("> ");
    fgets(buffer, MAX_MSG_SIZE, stdin);
    n = write(sock, buffer, strlen(buffer));
    if (n < 0) {
      perror("write");
      break;
    }
    printf("Sent %d bytes\n", n);
    n = read(sock, buffer, MAX_MSG_SIZE);
    if (n < 0) {
      perror("read");
      break;
    }
    printf("Received %d bytes\n", n);
  }

  close(sock);

  return 0;
}