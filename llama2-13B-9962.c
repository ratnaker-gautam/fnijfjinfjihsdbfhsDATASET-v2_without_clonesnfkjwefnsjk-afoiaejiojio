//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 5
#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
  int listen_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[MAX_PACKET_SIZE];
  int i;

  // Create a listening socket
  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the listening socket to the address and port
  if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(listen_fd, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      continue;
    }

    // Read data from the client
    read(client_fd, buffer, MAX_PACKET_SIZE);

    // Check if the client's IP address is 192.168.1.100
    if (buffer[0] != 192 || buffer[1] != 168 || buffer[2] != 1 || buffer[3] != 100) {
      // Drop the packet if it does not meet the criteria
      printf("Dropping packet from invalid IP address %s\n", inet_ntoa(client_addr.sin_addr));
      close(client_fd);
      continue;
    }

    // If the packet meets the criteria, print the contents
    printf("Received packet from client %s\n", inet_ntoa(client_addr.sin_addr));
    printf("Packet contents: %s\n", buffer);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}