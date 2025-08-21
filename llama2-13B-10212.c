//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(1234);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect failed");
    return 1;
  }

  printf("Connected to %s:%d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

  char buffer[1024];
  int i, j;
  for (i = 0; i < PORT_RANGE; i++) {
    j = snprintf(buffer, sizeof(buffer), "echo %d | %s", i, "telnet");
    if (j < 0 || j >= sizeof(buffer)) {
      perror("snprintf failed");
      break;
    }
    if (send(sock, buffer, j, 0) < 0) {
      perror("send failed");
      break;
    }

    char num[10];
    memset(num, 0, sizeof(num));
    if (recv(sock, num, sizeof(num), 0) > 0) {
      printf("Port %d is open\n", atoi(num));
    }
  }

  close(sock);
  return 0;
}