//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <math.h>

#define PORT_RANGE 1024
#define IP_ADDRESS_SIZE 4

int main() {
  int sock, port, i, j;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[1024];

  // Initialize socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1234);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connection
  if ((port = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Calculate range of possible ports
  int start = 1;
  int end = PORT_RANGE;
  int step = (end - start) / (IP_ADDRESS_SIZE * 2);

  // Iterate over possible ports
  for (i = start; i <= end; i += step) {
    // Send SYN packet to port i
    struct sockaddr_in client_addr;
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);
    sendto(sock, "SYN", strlen("SYN"), 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

    // Receive ACK packet
    recvfrom(sock, buffer, 1024, 0, (struct sockaddr *)&client_addr, &client_len);

    // Calculate distance between client and server
    int distance = pow(client_addr.sin_addr.s_addr - server_addr.sin_addr.s_addr, 2);

    // Print port and distance
    printf("%d %d\n", i, distance);
  }

  // Close socket
  close(sock);

  return 0;
}