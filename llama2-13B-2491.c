//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 10000 - 65535

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <target_ip>\n", argv[0]);
    return 1;
  }

  char *target_ip = argv[1];

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1025); // well known port for telnet
  inet_pton(AF_INET, target_ip, &server_addr.sin_addr);

  connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

  char buffer[1024];
  int bytes_sent = send(sock, "HELLO\n", 6, 0);
  if (bytes_sent < 0) {
    perror("send failed");
    close(sock);
    return 3;
  }

  int bytes_recv = recv(sock, buffer, 1024, 0);
  if (bytes_recv < 0) {
    perror("recv failed");
    close(sock);
    return 4;
  }

  printf("Received message: %s\n", buffer);

  // Perform port scanning
  for (int i = 1; i < 65535; i++) {
    char port_str[5];
    snprintf(port_str, 5, "%d", i);
    struct sockaddr_in port_addr;
    port_addr.sin_family = AF_INET;
    port_addr.sin_port = htons(i);
    inet_pton(AF_INET, target_ip, &port_addr.sin_addr);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("socket failed");
      continue;
    }

    connect(sock, (struct sockaddr *)&port_addr, sizeof(port_addr));

    char *message = "Hello, this is a port scan!";
    int bytes_sent2 = send(sock, message, strlen(message), 0);
    if (bytes_sent2 < 0) {
      perror("send failed");
      close(sock);
      continue;
    }

    int bytes_recv2 = recv(sock, buffer, 1024, 0);
    if (bytes_recv2 < 0) {
      perror("recv failed");
      close(sock);
      continue;
    }

    printf("Received message from port %d: %s\n", i, buffer);

    close(sock);
  }

  close(sock);

  return 0;
}