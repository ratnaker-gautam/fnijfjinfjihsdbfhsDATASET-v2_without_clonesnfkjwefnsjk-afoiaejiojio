//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
// Fallout Web Server

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// The wasteland awaits
int main(int argc, char **argv)
{
  // Listen on port 666
  int port = 666;

  // Open a socket to the void
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1)
  {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(port);

  // Bind the socket to the wasteland
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
  {
    perror("Socket bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for survivors
  if (listen(server_fd, 5) == -1)
  {
    perror("Socket listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  while (1)
  {
    // Welcome the wastelanders
    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1)
    {
      perror("Socket accept failed");
      continue;
    }

    // Radio contact established
    if (send(client_fd, "Greetings from the Fallout Web Server!\n", strlen("Greetings from the Fallout Web Server!\n"), 0) == -1)
    {
      perror("Socket send failed");
      close(client_fd);
      continue;
    }

    // Glowing green text
    char *html = "<html><body style=\"color: green;\"><h1>Fallout Web Server</h1></body></html>";
    if (send(client_fd, html, strlen(html), 0) == -1)
    {
      perror("Socket send failed");
      close(client_fd);
      continue;
    }

    // Close the connection
    close(client_fd);
  }

  // The wasteland goes on
  return 0;
}