//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// A curious web server that speaks in riddles!

// Function to handle client requests
void handle_client(int client_socket) {
  char request[1024];
  char response[1024];

  // Read the client's request
  recv(client_socket, request, sizeof(request), 0);

  // Parse the request and extract the path
  char *path = strtok(request, " ");
  if (path == NULL) {
    strcpy(response, "400 Bad Request");
    send(client_socket, response, strlen(response), 0);
    return;
  }

  // Handle different paths
  if (strcmp(path, "/") == 0) {
    // Handle the root path
    strcpy(response, "What hath two hands and a face but no arms and legs?\nA clock!");
  } else if (strcmp(path, "/riddle1") == 0) {
    // Handle the first riddle path
    strcpy(response, "I am always hungry, the more you feed me the more I grow, but when I'm thirsty, I get smaller. What am I?\nA fire!");
  } else if (strcmp(path, "/riddle2") == 0) {
    // Handle the second riddle path
    strcpy(response, "I have keys, but no locks. I have space, but no room. You can enter, but can't go outside. What am I?\nA keyboard!");
  } else {
    // Handle unknown paths
    strcpy(response, "404 Not Found");
  }

  // Send the response back to the client
  send(client_socket, response, strlen(response), 0);
}

// Main function
int main() {
  // Create a server socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address and port
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  while (1) {
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Handle the client request in a separate thread
    pthread_t thread;
    pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
  }

  // Close the server socket
  close(server_socket);

  return EXIT_SUCCESS;
}