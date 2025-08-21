//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Connect to the server
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(143);
  if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the login command
  const char *login = "LOGIN username password\r\n";
  if (send(sock, login, strlen(login), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the response
  char buf[1024];
  memset(buf, 0, sizeof(buf));
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the response
  printf("%s", buf);

  // Close the socket
  close(sock);

  return 0;
}