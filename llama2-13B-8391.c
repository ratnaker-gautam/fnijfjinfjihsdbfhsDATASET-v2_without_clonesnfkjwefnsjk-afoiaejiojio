//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONN 5

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      close(client_sock);
      continue;
    }

    // Check if the incoming packet is a TCP packet
    if (buffer[0] != 0x20 && buffer[0] != 0x10) {
      printf("Dropping packet: not a TCP packet\n");
      close(client_sock);
      continue;
    }

    // Check if the destination port is 8080
    if (buffer[1] != 0x8080) {
      printf("Dropping packet: incorrect destination port\n");
      close(client_sock);
      continue;
    }

    // Allow the packet to pass through
    printf("Allowing packet %s\n", buffer);

    // Echo back the received packet
    send(client_sock, buffer, bytes_read, 0);
  }

  close(sock);

  return 0;
}