//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surprised
// Hey there, what's this? A web server in C? Wow!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Wow, we're making a socket!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);

  // Oops, couldn't make the socket. Let's not freak out.
  if (sockfd == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Wait, we're binding the socket!
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Uh-oh, binding failed. This is getting scary.
  if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("Socket bind failed");
    exit(1);
  }

  // Woah, we're listening!
  if (listen(sockfd, 5) == -1) {
    perror("Socket listen failed");
    exit(1);
  }

  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  // What the heck? We're accepting a connection!
  int client_sockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);

  if (client_sockfd == -1) {
    perror("Socket accept failed");
    exit(1);
  }

  // Gasp! We're reading a request from the client!
  char request[1024];
  int bytes_received = recv(client_sockfd, request, 1024, 0);

  // Oh snap, the client didn't send anything.
  if (bytes_received == 0) {
    close(client_sockfd);
    close(sockfd);
    return 0;
  }

  // Whoa, we're sending a response to the client!
  char response[] = "HTTP/1.1 200 OK\r\n"
                     "Content-Type: text/plain\r\n"
                     "\r\n"
                     "Hello, world!";
  int bytes_sent = send(client_sockfd, response, strlen(response), 0);

  // Oops, sending failed. Not cool.
  if (bytes_sent == -1) {
    perror("Socket send failed");
    close(client_sockfd);
    close(sockfd);
    return 1;
  }

  // We did it! We sent the response to the client. Phew!
  close(client_sockfd);
  close(sockfd);

  return 0;
}