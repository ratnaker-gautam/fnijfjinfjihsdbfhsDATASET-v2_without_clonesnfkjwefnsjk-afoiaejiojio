//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  printf("Scanning ports on %s...\n", inet_ntoa(server_addr.sin_addr));

  for (int port = 1; port <= PORT_RANGE; port++) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket failed");
      continue;
    }

    // Connect to the server
    connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Send a SYN packet to the server
    char packet[1024];
    memset(packet, 0, 1024);
    packet[0] = 0x12; // SYN
    send(client_sock, packet, 1, 0);

    // Receive the response from the server
    char buffer[1024];
    recv(client_sock, buffer, 1024, 0);

    // Check if the response is a SYN-ACK
    if (buffer[0] == 0x13) {
      // If it is, then we have found an open port
      printf("Port %d is open on %s\n", port, inet_ntoa(server_addr.sin_addr));
    }

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}