//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define MAX_ESSIDS 100
#define ESSID_BUFFER_SIZE 33

typedef struct {
  int sockfd;
  char essids[MAX_ESSIDS][ESSID_BUFFER_SIZE];
  int num_essids;
} client_t;

int main() {
  // Create a socket for the server to listen on
  int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the server socket to the specified address and port
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_sockfd, MAX_CLIENTS) < 0) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Create an array of clients
  client_t clients[MAX_CLIENTS];
  int num_clients = 0;

  // Main server loop
  while (1) {
    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd < 0) {
      perror("accept");
      continue;
    }

    // Add the new client to the array of clients
    clients[num_clients].sockfd = client_sockfd;
    clients[num_clients].num_essids = 0;
    num_clients++;

    // Get the ESSIDs from the client
    char essid_buffer[ESSID_BUFFER_SIZE];
    while (recv(client_sockfd, essid_buffer, ESSID_BUFFER_SIZE, 0) > 0) {
      strcpy(clients[num_clients].essids[clients[num_clients].num_essids], essid_buffer);
      clients[num_clients].num_essids++;
    }

    // Send the list of ESSIDs to all clients
    for (int i = 0; i < num_clients; i++) {
      for (int j = 0; j < clients[i].num_essids; j++) {
        send(clients[i].sockfd, clients[i].essids[j], ESSID_BUFFER_SIZE, 0);
      }
    }
  }

  // Close the server socket
  close(server_sockfd);

  return EXIT_SUCCESS;
}