//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  int result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (result < 0) {
    perror("connect failed");
    close(sock);
    return 3;
  }

  int port = 0;
  char buffer[1024];
  while (port < PORT_RANGE) {
    result = send(sock, buffer, 1024, 0);
    if (result < 0) {
      perror("send failed");
      break;
    }

    result = recv(sock, buffer, 1024, 0);
    if (result < 0) {
      perror("recv failed");
      break;
    }

    if (strstr(buffer, "open") != NULL) {
      port = ntohs(inet_pton(AF_INET, buffer + 4, &server_addr.sin_port));
      break;
    }
  }

  close(sock);
  printf("Port %d is open\n", port);

  return 0;
}