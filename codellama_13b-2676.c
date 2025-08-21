//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <mailbox_name>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  char buf[BUFSIZE];
  char cmd[BUFSIZE];
  snprintf(cmd, BUFSIZE, "USER %s\r\n", argv[1]);
  if (send(sock, cmd, strlen(cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  if (recv(sock, buf, BUFSIZE, 0) == -1) {
    perror("recv");
    return 1;
  }

  char *p = strstr(buf, "+OK");
  if (p == NULL) {
    printf("Invalid response: %s\n", buf);
    return 1;
  }

  snprintf(cmd, BUFSIZE, "PASS %s\r\n", argv[2]);
  if (send(sock, cmd, strlen(cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  if (recv(sock, buf, BUFSIZE, 0) == -1) {
    perror("recv");
    return 1;
  }

  p = strstr(buf, "+OK");
  if (p == NULL) {
    printf("Invalid response: %s\n", buf);
    return 1;
  }

  snprintf(cmd, BUFSIZE, "RETR 1\r\n");
  if (send(sock, cmd, strlen(cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  if (recv(sock, buf, BUFSIZE, 0) == -1) {
    perror("recv");
    return 1;
  }

  p = strstr(buf, "+OK");
  if (p == NULL) {
    printf("Invalid response: %s\n", buf);
    return 1;
  }

  char *msg = buf + strlen(p);
  printf("%s\n", msg);

  snprintf(cmd, BUFSIZE, "QUIT\r\n");
  if (send(sock, cmd, strlen(cmd), 0) == -1) {
    perror("send");
    return 1;
  }

  if (recv(sock, buf, BUFSIZE, 0) == -1) {
    perror("recv");
    return 1;
  }

  p = strstr(buf, "+OK");
  if (p == NULL) {
    printf("Invalid response: %s\n", buf);
    return 1;
  }

  close(sock);
  return 0;
}