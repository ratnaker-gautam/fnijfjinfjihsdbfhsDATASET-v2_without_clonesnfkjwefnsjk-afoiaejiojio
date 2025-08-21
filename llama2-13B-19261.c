//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_PLAYERS 10

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];
  int port, i, j;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(12345);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_PLAYERS) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  // Loop forever to handle incoming connections
  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    // Send a message to the client to start the scan
    send(client_sock, "Start scanning!", 12, 0);

    // Receive the port list from the client
    recv(client_sock, buffer, 256, 0);
    port = atoi(buffer);

    // Scan the target host for open ports
    for (i = 0; i < PORT_RANGE; i++) {
      struct sockaddr_in target_addr;
      target_addr.sin_family = AF_INET;
      target_addr.sin_addr.s_addr = htonl(INADDR_ANY);
      target_addr.sin_port = htons(i + 1);

      // Send a probe packet to the target host
      sendto(client_sock, buffer, 12, 0, (struct sockaddr *)&target_addr, sizeof(target_addr));

      // Receive the response packet from the target host
      recvfrom(client_sock, buffer, 256, 0, (struct sockaddr *)&target_addr, &client_len);

      // Check if the port is open
      if (ntohl(target_addr.sin_port) == i + 1) {
        printf("Port %d is open\n", i + 1);
        port++;
      }
    }

    // Send the final port list to the client
    send(client_sock, "Ports found: ", 12, 0);
    for (j = 0; j < port; j++) {
      send(client_sock, buffer, 12, 0);
      buffer[12] = '\0';
    }
    send(client_sock, "\n", 1, 0);

    // Close the client socket
    close(client_sock);
  }

  return 0;
}