//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  while (1) {
    read(sock, buffer, BUFFER_SIZE);
    printf("Received message: %s\n", buffer);

    char *message = "You have been hacked!";
    send(sock, message, strlen(message), 0);

    char *new_message = "Your system has been compromised!";
    send(sock, new_message, strlen(new_message), 0);

    char *root_password = "password123";
    send(sock, root_password, strlen(root_password), 0);

    char *shell_command = "/bin/bash";
    send(sock, shell_command, strlen(shell_command), 0);

    char *exit_command = "exit";
    send(sock, exit_command, strlen(exit_command), 0);

    printf("Server: %s\n", buffer);
  }

  close(sock);
  return 0;
}