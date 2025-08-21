//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 143
#define BUFSIZE 1024
#define SERVER "imap.example.com"
#define USER "username"
#define PASSWORD "password"

int main() {
  int sock;
  struct sockaddr_in server_addr;
  char buf[BUFSIZE];
  size_t n;

  // create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // set up server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  // connect to server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // send user and password
  snprintf(buf, BUFSIZE, "USER %s\r\n", USER);
  n = send(sock, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  snprintf(buf, BUFSIZE, "PASS %s\r\n", PASSWORD);
  n = send(sock, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  // send command
  snprintf(buf, BUFSIZE, "CAPABILITY\r\n");
  n = send(sock, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  // receive response
  n = recv(sock, buf, BUFSIZE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }

  printf("Response: %s\n", buf);

  // close socket
  close(sock);

  return 0;
}