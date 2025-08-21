//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: rigorous
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

#define PORT 8080

typedef struct sockaddr_in sockaddr_in;

void *handle_client(void *socket_desc) {
  int sock = *(int *)socket_desc;
  char buffer[1024] = {0};
  int read_size = 0;

  while ((read_size = read(sock, buffer, 1024)) > 0) {
    printf("Client: %s\n", buffer);
    
    // Convert the message to uppercase and send it back to the client
    for (int i = 0; i < read_size; i++) {
      buffer[i] = toupper(buffer[i]);
    }
    
    write(sock, buffer, read_size);
  }
  
  if (read_size == 0) {
    printf("Client disconnected\n");
  } else if (read_size < 0) {
    perror("Error reading from client");
  }

  free(socket_desc);
  return NULL;
}

int main(int argc, char const *argv[]) {
  int server_fd, new_socket;
  struct sockaddr_in address;
  int opt = 1;
  int addrlen = sizeof(address);
  pthread_t thread_id;
  
  // Create a socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Failed to create socket");
    exit(EXIT_FAILURE);
  }
  
  // Set socket options
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("Failed to set socket options");
    exit(EXIT_FAILURE);
  }
  
  // Bind the socket to the address
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);
  
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Failed to bind socket");
    exit(EXIT_FAILURE);
  }
  
  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Failed to listen on socket");
    exit(EXIT_FAILURE);
  }
  
  printf("Server listening on port %d\n", PORT);
  
  while (1) {
    // Accept a new connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
      perror("Failed to accept connection");
      exit(EXIT_FAILURE);
    }
    
    // Create a new thread to handle the client
    pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket);
    pthread_detach(thread_id);
  }
  
  // Close the server socket
  close(server_fd);
  
  return 0;
}