//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scan_ports(int sock, int start, int end) {
  int i;
  for (i = start; i <= end; i++) {
    char port_str[5];
    snprintf(port_str, sizeof(port_str), "%d", i);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(i);
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
      printf("Port %s is open\n", port_str);
      close(sock);
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 2;
  }

  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(8080);
  server.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect");
    close(sock);
    return 3;
  }

  scan_ports(sock, 1, PORT_RANGE);

  close(sock);

  return 0;
}