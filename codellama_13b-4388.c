//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: optimized
#include <sys/socket.h>
  #include <sys/types.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <unistd.h>
  #include <errno.h>

  int main(int argc, char *argv[]) {
      int sock, new_sock, n;
      char buffer[1024];
      struct sockaddr_in server, client;
      socklen_t client_len = sizeof(client);

      if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
          perror("socket failed");
          exit(1);
      }

      server.sin_family = AF_INET;
      server.sin_addr.s_addr = INADDR_ANY;
      server.sin_port = htons(8888);

      if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
          perror("bind failed");
          exit(1);
      }

      if (listen(sock, 3) < 0) {
          perror("listen");
          exit(1);
      }

      printf("Server is ready...\n");

      while (1) {
          if ((new_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
              perror("accept");
              exit(1);
          }

          printf("New connection accepted\n");

          while ((n = read(new_sock, buffer, 1024)) > 0) {
              printf("%s", buffer);
              if (send(new_sock, buffer, n, 0) < 0) {
                  perror("send");
                  exit(1);
              }
          }

          if (n < 0) {
              perror("read");
              exit(1);
          }

          printf("Connection closed\n");
      }

      close(sock);
      return 0;
  }