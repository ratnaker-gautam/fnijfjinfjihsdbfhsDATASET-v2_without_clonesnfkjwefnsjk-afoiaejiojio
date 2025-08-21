//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void recv_data(int sock) {
  char buffer[BUFFER_SIZE];
  int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
  if (bytes_received > 0) {
    printf("Received message from client: %s\n", buffer);
    // Process the received message
    // ...
  } else if (bytes_received == 0) {
    printf("Client disconnected\n");
  } else {
    perror("recv() error");
  }
}

void send_data(int sock) {
  char buffer[BUFFER_SIZE];
  int bytes_sent = send(sock, buffer, BUFFER_SIZE, 0);
  if (bytes_sent > 0) {
    printf("Sent message to client: %s\n", buffer);
  } else {
    perror("send() error");
  }
}

void* server_thread(void* arg) {
  int sock = (*(int*)arg);
  while (1) {
    recv_data(sock);
    usleep(100000); // 100ms sleep
  }
  return NULL;
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() error");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() error");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen() error");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept() error");
      exit(EXIT_FAILURE);
    }

    // Fork a new thread to handle the client connection
    pid_t tid = fork();
    if (tid == 0) {
      // Child thread
      server_thread((void*)&client_sock);
      exit(EXIT_SUCCESS);
    } else if (tid > 0) {
      // Parent thread
      continue;
    } else {
      perror("fork() error");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}