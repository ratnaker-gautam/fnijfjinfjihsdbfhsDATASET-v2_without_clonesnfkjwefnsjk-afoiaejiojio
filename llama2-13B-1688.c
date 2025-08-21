//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Not enough arguments! Please specify a target IP address.\n");
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  char buffer[1024];

  // Iterate through the port range
  for (int i = 1; i <= PORT_RANGE; i++) {
    server_addr.sin_port = htons(i);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send a SYN packet to the target
    send(sock, "Hello, my dear port!", 13, 0);

    // Receive a SYN-ACK packet back
    recv(sock, buffer, 1024, 0);

    // Check if the port is open
    if (buffer[0] == 0x13 && buffer[1] == 0x0B) {
      printf("Port %d is open! (%s)\n", i, inet_ntoa(server_addr.sin_addr));
    } else {
      printf("Port %d is closed... boo! (%s)\n", i, inet_ntoa(server_addr.sin_addr));
    }

    close(sock);
  }

  return 0;
}