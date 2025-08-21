//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <string.h>
#include <time.h>

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the QoS parameters
#define PRIORITY_LOW 0
#define PRIORITY_MEDIUM 1
#define PRIORITY_HIGH 2
#define BANDWIDTH_LOW 1000
#define BANDWIDTH_MEDIUM 5000
#define BANDWIDTH_HIGH 10000

// Define the QoS structure
typedef struct {
  int priority;
  int bandwidth;
} QoS;

// Function to handle client connections
void handle_client(int client_socket) {
  // Get the client's QoS requirements
  QoS qos;
  recv(client_socket, &qos, sizeof(qos), 0);

  // Set the QoS parameters on the client socket
  int priority = qos.priority;
  int bandwidth = qos.bandwidth;
  setsockopt(client_socket, SOL_SOCKET, SO_PRIORITY, &priority, sizeof(priority));
  setsockopt(client_socket, SOL_SOCKET, SO_SNDBUF, &bandwidth, sizeof(bandwidth));
  setsockopt(client_socket, SOL_SOCKET, SO_RCVBUF, &bandwidth, sizeof(bandwidth));

  // Send a message to the client to confirm the QoS settings
  char message[100];
  sprintf(message, "QoS settings confirmed: priority = %d, bandwidth = %d", priority, bandwidth);
  send(client_socket, message, strlen(message), 0);

  // Close the client socket
  close(client_socket);
}

int main() {
  // Create the server socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the server socket to the specified address and port
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(12345);
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for client connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept client connections and handle them in a loop
  while (1) {
    // Accept a client connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Handle the client connection in a separate thread
    pthread_t thread;
    pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}