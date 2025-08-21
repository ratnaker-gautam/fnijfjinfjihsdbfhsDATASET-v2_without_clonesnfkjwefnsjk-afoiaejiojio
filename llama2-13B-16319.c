//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char name[100];
    printf("New client connected! What is your name? ");
    fgets(name, 100, stdin);
    printf("Hello, %s! Please enter a message: ", name);

    char message[100];
    fgets(message, 100, stdin);

    // Send a personalized greeting and a random joke back to the client
    char greeting[] = "Hello, my dear friend! I hope you're having a fantastic day. Did you know that the average chicken lays 280 eggs per year?";
    char joke[] = "Why did the tomato turn red? Because it saw the salad dressing!";
    send(client_sock, greeting, strlen(greeting), 0);
    send(client_sock, joke, strlen(joke), 0);

    // Close the socket and move on to the next client
    close(client_sock);
  }

  return 0;
}