//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Chat server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      exit(EXIT_FAILURE);
    }

    printf("Client message: %s\n", buffer);

    char* message = "Hello, brave adventurer!";
    send(client_sock, message, strlen(message), 0);

    char* prompt = "> ";
    char user_input[1024];
    printf("%s", prompt);
    fgets(user_input, 1024, stdin);
    printf("User input: %s\n", user_input);

    send(client_sock, user_input, strlen(user_input), 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}