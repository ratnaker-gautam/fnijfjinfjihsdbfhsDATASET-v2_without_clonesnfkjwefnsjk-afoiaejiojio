//GEMINI-pro DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct {
  int socket;
  char name[32];
  int score;
} client_t;

int main() {
  int server_socket, client_socket, client_len;
  struct sockaddr_in server_addr, client_addr;
  client_t clients[MAX_CLIENTS];
  int num_clients = 0;

  // Create server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Error creating server socket");
    return EXIT_FAILURE;
  }

  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(PORT);

  // Bind server socket to address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Error binding server socket to address");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("Error listening for incoming connections");
    return EXIT_FAILURE;
  }

  // Main game loop
  while (1) {
    // Accept new connections
    client_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
    if (client_socket == -1) {
      perror("Error accepting new connection");
      continue;
    }

    // Add new client to list of clients
    clients[num_clients].socket = client_socket;
    clients[num_clients].score = 0;
    strcpy(clients[num_clients].name, "Player");
    num_clients++;

    // Send welcome message to new client
    char welcome_msg[128];
    sprintf(welcome_msg, "Welcome to the game, %s! There are currently %d players online.\n", clients[num_clients].name, num_clients);
    if (send(client_socket, welcome_msg, strlen(welcome_msg), 0) == -1) {
      perror("Error sending welcome message to new client");
      continue;
    }

    // Send list of clients to all clients
    char client_list_msg[1024];
    sprintf(client_list_msg, "Current players online:\n");
    for (int i = 0; i < num_clients; i++) {
      strcat(client_list_msg, clients[i].name);
      strcat(client_list_msg, "\n");
    }
    for (int i = 0; i < num_clients; i++) {
      if (send(clients[i].socket, client_list_msg, strlen(client_list_msg), 0) == -1) {
        perror("Error sending list of clients to client");
        continue;
      }
    }

    // Handle client messages
    char buffer[1024];
    while (1) {
      memset(buffer, 0, sizeof(buffer));
      if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
        // Client disconnected
        printf("Client %s disconnected.\n", clients[num_clients].name);
        num_clients--;
        break;
      }

      // Process client message
      if (strncmp(buffer, "quit", 4) == 0) {
        // Client wants to quit
        printf("Client %s quit the game.\n", clients[num_clients].name);
        num_clients--;
        break;
      } else if (strncmp(buffer, "score", 5) == 0) {
        // Client wants to know their score
        char score_msg[64];
        sprintf(score_msg, "Your score is %d.\n", clients[num_clients].score);
        if (send(client_socket, score_msg, strlen(score_msg), 0) == -1) {
          perror("Error sending score message to client");
          continue;
        }
      } else {
        // Client sent a message
        printf("Client %s sent message: %s\n", clients[num_clients].name, buffer);
        for (int i = 0; i < num_clients; i++) {
          if (send(clients[i].socket, buffer, strlen(buffer), 0) == -1) {
            perror("Error sending message to client");
            continue;
          }
        }
      }
    }
  }

  // Close server socket
  close(server_socket);

  return EXIT_SUCCESS;
}