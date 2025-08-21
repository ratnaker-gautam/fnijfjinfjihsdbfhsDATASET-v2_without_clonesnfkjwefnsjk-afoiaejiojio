//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: happy
// Ping Test Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PING_DATA_SIZE 16
#define PING_TIMEOUT 2

int main(int argc, char *argv[]) {
  int sock, n, i;
  struct sockaddr_in serv_addr;
  char *host = argv[1];
  char *msg = "Hello, World!";
  char recv_buf[PING_DATA_SIZE];

  if (argc != 2) {
    printf("Usage: %s <hostname>\n", argv[0]);
    return 1;
  }

  if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("socket");
    return 1;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(host);
  serv_addr.sin_port = htons(1);

  if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    return 1;
  }

  if (send(sock, msg, strlen(msg), 0) < 0) {
    perror("send");
    return 1;
  }

  n = recv(sock, recv_buf, PING_DATA_SIZE, 0);
  if (n < 0) {
    perror("recv");
    return 1;
  }

  printf("Received %d bytes from %s: %s\n", n, host, recv_buf);

  close(sock);
  return 0;
}