//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define POP3_PORT 110

void print_usage() {
  printf("Usage: pop3_client <server> <user> <pass>\n");
  exit(1);
}

int main(int argc, char **argv) {
  if (argc != 4) {
    print_usage();
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  if (inet_aton(argv[1], &server_addr.sin_addr) == 0) {
    printf("Invalid server IP address\n");
    exit(1);
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  char buf[1024];
  memset(buf, 0, sizeof(buf));
  if (recv(sock, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "USER %s\r\n", argv[2]);
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (recv(sock, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "PASS %s\r\n", argv[3]);
  if (send(sock, buf, strlen(buf), 0) == -1) {
    perror("send");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (recv(sock, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  close(sock);
  return 0;
}