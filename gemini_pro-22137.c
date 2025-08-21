//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFF_SIZE 1024

int main() {
   // Create a listening socket
   int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
   if (listen_sock < 0) {
      perror("socket");
      return -1;
   }

   // Bind the socket to the address and port
   struct sockaddr_in listen_addr;
   memset(&listen_addr, 0, sizeof(listen_addr));
   listen_addr.sin_family = AF_INET;
   listen_addr.sin_port = htons(8080);
   listen_addr.sin_addr.s_addr = htonl(INADDR_ANY);
   if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
      perror("bind");
      return -1;
   }

   // Listen for incoming connections
   if (listen(listen_sock, 5) < 0) {
      perror("listen");
      return -1;
   }

   // Accept incoming connections
   while (1) {
      // Accept the connection
      int client_sock = accept(listen_sock, NULL, NULL);
      if (client_sock < 0) {
         perror("accept");
         continue;
      }

      // Read the request from the client
      char request[BUFF_SIZE];
      memset(request, 0, sizeof(request));
      int bytes_read = read(client_sock, request, BUFF_SIZE);
      if (bytes_read < 0) {
         perror("read");
         close(client_sock);
         continue;
      }

      // Parse the request
      char *method = strtok(request, " ");
      char *path = strtok(NULL, " ");
      char *version = strtok(NULL, "\r\n");

      // Send a response to the client
      char response[BUFF_SIZE];
      memset(response, 0, sizeof(response));
      sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %lu\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>", strlen("Hello, world!"));
      int bytes_written = write(client_sock, response, strlen(response));
      if (bytes_written < 0) {
         perror("write");
         close(client_sock);
         continue;
      }

      // Close the connection
      close(client_sock);
   }

   // Close the listening socket
   close(listen_sock);

   return 0;
}