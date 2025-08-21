//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Function to create a socket
int create_socket() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }
  return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, struct sockaddr_in *serv_addr) {
  if (bind(sock, (struct sockaddr *)serv_addr, sizeof(struct sockaddr_in)) < 0) {
    perror("binding failed");
    exit(1);
  }
  return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(1);
  }
  return sock;
}

// Function to accept an incoming connection
int accept_connection(int sock) {
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(struct sockaddr_in);
  int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }
  return client_sock;
}

// Function to send and receive data using a socket
int send_receive(int sock, char *message) {
  int sent = send(sock, message, strlen(message), 0);
  if (sent < 0) {
    perror("sending failed");
    exit(1);
  }
  char buffer[1024];
  int received = recv(sock, buffer, 1024, 0);
  if (received < 0) {
    perror("receiving failed");
    exit(1);
  }
  printf("Received message: %s\n", buffer);
  return received;
}

int main() {
  int sock = create_socket();
  if (sock < 0) {
    exit(1);
  }

  struct sockaddr_in serv_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  bind_socket(sock, &serv_addr);
  listen_socket(sock);

  while (1) {
    int client_sock = accept_connection(sock);
    char message[] = "Hello, client!";
    send_receive(client_sock, message);
    close(client_sock);
  }

  return 0;
}