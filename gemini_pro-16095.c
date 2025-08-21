//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFSIZE 1024

int main() {
  int server_sockfd, client_sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char buf[BUFSIZE];

  // Create the server socket
  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the server address
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  printf("The HTTP proxy is now up and running! Let's connect the world!\n");

  // Accept incoming connections
  while (1) {
    // Accept a new connection
    client_addr_len = sizeof(client_addr);
    client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
      perror("accept");
      continue;
    }

    printf("Yay! A new client has connected from %s:%d!\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read the request from the client
    int bytes_received = read(client_sockfd, buf, BUFSIZE);
    if (bytes_received == -1) {
      perror("read");
      close(client_sockfd);
      continue;
    }

    // Parse the request
    char *host = NULL;
    char *path = NULL;
    char *method = NULL;
    char *version = NULL;
    sscanf(buf, "%s %s %s", method, path, version);

    // Get the hostname from the path
    char *hostname = strstr(path, "://");
    if (hostname == NULL) {
      hostname = path;
    } else {
      hostname += 3;
      path = strchr(hostname, '/');
      if (path == NULL) {
        path = "/";
      }
    }

    // Get the port number from the hostname
    char *portnum = strchr(hostname, ':');
    if (portnum == NULL) {
      portnum = "80";
    } else {
      *portnum++ = '\0';
    }

    // Connect to the remote server
    int remote_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_sockfd == -1) {
      perror("socket");
      close(client_sockfd);
      continue;
    }

    struct hostent *host_entry = gethostbyname(hostname);
    if (host_entry == NULL) {
      perror("gethostbyname");
      close(client_sockfd);
      continue;
    }

    struct sockaddr_in remote_addr;
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(atoi(portnum));
    remote_addr.sin_addr = *(struct in_addr *)host_entry->h_addr_list[0];

    if (connect(remote_sockfd, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) == -1) {
      perror("connect");
      close(client_sockfd);
      continue;
    }

    // Send the request to the remote server
    write(remote_sockfd, buf, bytes_received);

    // Read the response from the remote server
    bytes_received = read(remote_sockfd, buf, BUFSIZE);
    if (bytes_received == -1) {
      perror("read");
      close(client_sockfd);
      continue;
    }

    // Send the response to the client
    write(client_sockfd, buf, bytes_received);

    // Close the client socket
    close(client_sockfd);

    // Close the remote socket
    close(remote_sockfd);
  }

  // Close the server socket
  close(server_sockfd);

  return EXIT_SUCCESS;
}