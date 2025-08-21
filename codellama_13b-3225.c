//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
/*
 * A POP3 client example program
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 110
#define BUFSIZE 1024
#define USER "user"
#define PASS "pass"

int main() {
  int sock;
  struct sockaddr_in addr;
  char buf[BUFSIZE];
  char msg[BUFSIZE];
  int n;

  /* Create a socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  /* Set the server address and port */
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  /* Connect to the server */
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    return 1;
  }

  /* Send the username */
  snprintf(msg, sizeof(msg), "USER %s\r\n", USER);
  if (send(sock, msg, strlen(msg), 0) < 0) {
    perror("send");
    return 1;
  }

  /* Send the password */
  snprintf(msg, sizeof(msg), "PASS %s\r\n", PASS);
  if (send(sock, msg, strlen(msg), 0) < 0) {
    perror("send");
    return 1;
  }

  /* Get the response */
  n = recv(sock, buf, BUFSIZE, 0);
  if (n < 0) {
    perror("recv");
    return 1;
  }

  /* Print the response */
  printf("%s\n", buf);

  /* Close the socket */
  close(sock);

  return 0;
}