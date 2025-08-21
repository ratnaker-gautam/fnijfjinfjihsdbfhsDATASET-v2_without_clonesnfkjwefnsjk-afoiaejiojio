//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Initialize server socket
int init_server(int port) {
  int server_socket, addr_len;
  struct sockaddr_in server_addr;

  server_socket = socket(AF_INET, SOCK_STREAM, 0);

  if (server_socket == -1) {
    perror("Server socket creation failed");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(port);

  addr_len = sizeof(server_addr);

  if (bind(server_socket, (struct sockaddr*)&server_addr, (socklen_t)addr_len) == -1) {
    perror("Server bind failed");
    exit(1);
  }

  if (listen(server_socket, 5) == -1) {
    perror("Server listen failed");
    exit(1);
  }

  return server_socket;
}

// Initialize client socket
int init_client(char* server_ip, int port) {
  int client_socket, addr_len;
  struct sockaddr_in server_addr;

  client_socket = socket(AF_INET, SOCK_STREAM, 0);

  if (client_socket == -1) {
    perror("Client socket creation failed");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(server_ip);
  server_addr.sin_port = htons(port);

  addr_len = sizeof(server_addr);

  if (connect(client_socket, (struct sockaddr*)&server_addr, (socklen_t)addr_len) == -1) {
    perror("Client connect failed");
    exit(1);
  }

  return client_socket;
}

// Server thread
void* server_thread(void* arg) {
  int server_socket = *((int*)arg);
  int client_socket;

  while (1) {
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("Server accept failed");
      continue;
    }

    char message[1024];

    recv(client_socket, message, sizeof(message), 0);
    printf("Received message from client: %s\n", message);

    strcpy(message, "Your message has been received!");
    send(client_socket, message, sizeof(message), 0);

    close(client_socket);
  }
}

// Client thread
void* client_thread(void* arg) {
  char* server_ip = *((char**)arg);
  int port = *((int*)arg+1);
  int client_socket = init_client(server_ip, port);

  char message[1024];

  strcpy(message, "Hello from the enchanted forest!");
  send(client_socket, message, sizeof(message), 0);

  recv(client_socket, message, sizeof(message), 0);
  printf("Received message from server: %s\n", message);
}

int main() {
  // Initialize server and client socket addresses
  int server_socket = init_server(5000);
  char* server_ip = "127.0.0.1";
  int port = 5000;

  // Create threads to handle server and client communication
  pthread_t server_thread_id, client_thread_id;
  pthread_create(&server_thread_id, NULL, server_thread, (void*)&server_socket);
  pthread_create(&client_thread_id, NULL, client_thread, (void*)&server_ip, &port);

  // Join threads to wait for completion
  pthread_join(server_thread_id, NULL);
  pthread_join(client_thread_id, NULL);

  // Close sockets
  close(server_socket);

  return 0;
}