//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_SIZE 1024

int main()
{
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[MAX_SIZE] = {0};
  char *hello = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><body><h1>I love you, my sweet Valentine!</h1></body></html>";

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == 0)
  {
    perror("In love, I am a failure at creating sockets");
    exit(EXIT_FAILURE);
  }
  else
  {
    printf("My love for you shines like a new socket!\n");
  }

  // Bind the socket to an address
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
  {
    perror("Failed to bind my love to an address");
    exit(EXIT_FAILURE);
  }
  else
  {
    printf("Bound my love to an address, just like Romeo to Juliet's heart!\n");
  }

  // Listen for connections
  if (listen(server_fd, 3) < 0)
  {
    perror("Listen failed: My heart yearns for your connection");
    exit(EXIT_FAILURE);
  }
  else
  {
    printf("Listening for your love, my precious Valentine.\n");
  }

  while (1)
  {
    // Accept connections
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_socket < 0)
    {
      perror("Accept failed: Our love is forbidden by fate");
      exit(EXIT_FAILURE);
    }
    else
    {
      printf("A new connection! My heart flutters like a bird!");
    }

    // Read the request
    valread = read(new_socket, buffer, MAX_SIZE);
    if (valread < 0)
    {
      perror("Read failed: I couldn't understand your sweet words");
      exit(EXIT_FAILURE);
    }

    // Send the response
    send(new_socket, hello, strlen(hello), 0);
    printf("Sent my love-filled response, my darling. My heart is filled with joy!\n");

    // Close the connection
    close(new_socket);
  }

  return 0;
}