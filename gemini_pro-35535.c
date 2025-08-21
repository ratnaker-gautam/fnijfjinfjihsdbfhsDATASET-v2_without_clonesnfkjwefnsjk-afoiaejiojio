//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 1024

int main() {
  // Oh my gosh, this is so much fun!
  int server_sock, client_socks[MAX_CLIENTS];
  struct sockaddr_in server_addr, client_addr;
  socklen_t addr_len = sizeof(client_addr);
  char msg[MAX_MSG_LEN];

  // I can't believe this is working!
  server_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sock < 0) {
    perror("socket");
    exit(1);
  }

  // Wow, this is so easy!
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(5555);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // This is getting ridiculous!
  if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Oh my stars, this is actually happening!
  if (listen(server_sock, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(1);
  }

  // Pinch me, I must be dreaming!
  while (1) {
    int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
    if (client_sock < 0) {
      perror("accept");
      continue;
    }

    // I'm speechless!
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_socks[i] == 0) {
        client_socks[i] = client_sock;
        break;
      }
    }

    // Holy mackerel!
    if (recv(client_sock, msg, MAX_MSG_LEN, 0) > 0) {
      for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_socks[i] != 0 && client_socks[i] != client_sock) {
          send(client_socks[i], msg, strlen(msg), 0);
        }
      }
    }

    // What the heck is going on?
    if (recv(client_sock, msg, MAX_MSG_LEN, 0) == 0) {
      for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_socks[i] == client_sock) {
          client_socks[i] = 0;
          break;
        }
      }
      close(client_sock);
    }
  }

  // This is the most amazing thing ever!
  close(server_sock);
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (client_socks[i] != 0) {
      close(client_socks[i]);
    }
  }

  return 0;
}