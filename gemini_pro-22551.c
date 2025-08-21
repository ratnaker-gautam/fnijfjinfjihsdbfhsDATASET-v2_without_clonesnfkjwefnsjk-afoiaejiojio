//GEMINI-pro DATASET v1.0 Category: Networking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Welcome message
char welcome_msg[] = "Welcome to the thrilling world of networking! Brace yourself for an electrifying adventure in the depths of bytes and connections.\n";

// Server setup and client connection
int main() {
  // Ignite the server's fiery engine
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket creation failed. Bummer!");
    return EXIT_FAILURE;
  }

  // Set up the server's lair
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080); // Port number: 8080, the gateway to excitement
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost: the server's home turf

  // Bind the server to its lair
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Binding failed. The server couldn't find its home!");
    return EXIT_FAILURE;
  }

  // Server ready, listening for brave clients
  if (listen(server_socket, 5) == -1) {
    perror("Listen failed. No clients can hear the server's call!");
    return EXIT_FAILURE;
  }

  // Accept a client's eager connection
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
  if (client_socket == -1) {
    perror("Accept failed. No clients could sneak into the server's lair!");
    return EXIT_FAILURE;
  }

  // Greet the client with open arms
  if (send(client_socket, welcome_msg, strlen(welcome_msg), 0) == -1) {
    perror("Send failed. Welcome message couldn't reach the client!");
    return EXIT_FAILURE;
  }

  // Infinite loop for ongoing communication
  while (1) {
    // Receive the client's message
    char client_msg[1024];
    int recv_len = recv(client_socket, client_msg, 1024, 0);

    // Check if the client has disconnected
    if (recv_len == 0) {
      printf("Client disconnected. Farewell, brave explorer!\n");
      break;
    } else if (recv_len == -1) {
      perror("Receive failed. Messages couldn't reach the server!");
      return EXIT_FAILURE;
    }

    // Process the client's message
    printf("Client: %s\n", client_msg);

    // Craft a witty response
    char server_msg[] = "Your message has been received, intrepid traveler! The server is always ready for adventure.";
    if (send(client_socket, server_msg, strlen(server_msg), 0) == -1) {
      perror("Send failed. Server's response couldn't reach the client!");
      return EXIT_FAILURE;
    }
  }

  // Close the sockets, bid farewell
  close(client_socket);
  close(server_socket);
  printf("Server closed. May your future connections be filled with excitement!\n");
  return EXIT_SUCCESS;
}