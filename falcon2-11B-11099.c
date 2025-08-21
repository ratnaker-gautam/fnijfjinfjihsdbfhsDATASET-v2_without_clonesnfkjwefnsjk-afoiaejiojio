//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 2222
#define BACKLOG 5
#define MAXLINE 1024

void handle_client(int client_socket) {
  char buffer[MAXLINE];
  while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
    send(client_socket, buffer, strlen(buffer), 0);
  }
}

void* thread_function(void* arg) {
  int client_socket = *(int*)arg;
  handle_client(client_socket);
  return NULL;
}

int main() {
  int server_socket, client_socket, n;
  struct sockaddr_in server_addr, client_addr;
  struct sigaction sa;
  int flag = 1;

  sa.sa_handler = SIG_IGN;
  sigaction(SIGPIPE, &sa, NULL);

  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
  listen(server_socket, BACKLOG);

  while (1) {
    client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &n);

    pid_t pid = fork();
    if (pid < 0) {
      printf("Error: Fork failed.\n");
      continue;
    } else if (pid == 0) {
      close(server_socket);
      handle_client(client_socket);
      exit(0);
    } else {
      close(client_socket);
      waitpid(pid, NULL, 0);
    }
  }

  return 0;
}