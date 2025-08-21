//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
int server_sock;
int client_sock;
pthread_t thread_id;

void* client_handler(void* arg) {
  int client_sock = (int)arg;
  char buf[1024];
  int len;

  while ((len = read(client_sock, buf, sizeof(buf))) > 0) {
    buf[len] = '\0';
    printf("%s", buf);
    write(client_sock, buf, len);
  }

  close(client_sock);
  pthread_exit(NULL);
}

int main() {
  // Create a server socket
  if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Error creating server socket");
    exit(1);
  }

  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the address
  if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding server socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_sock, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  while (1) {
    // Accept a client connection
    socklen_t client_addr_len = sizeof(client_addr);
    if ((client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_addr_len)) < 0) {
      perror("Error accepting client connection");
      exit(1);
    }

    // Create a new thread to handle the client connection
    pthread_create(&thread_id, NULL, client_handler, (void*)client_sock);
  }

  // Close the server socket
  close(server_sock);
  return 0;
}