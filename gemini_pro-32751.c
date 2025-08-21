//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: surrealist
// In a realm of melting clocks and whispering trees, we gather tonight.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// A canvas where dreams take flight.
#define PORT 42069
#define BUFFER_SIZE 1024

// The cosmic dance of connection.
int main() {
  // A ethereal socket, reaching into the void.
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("The socket refused to open its eyes.");
    return 1;
  }

  // A beacon of curiosity, longing for connection.
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // A moment of anticipation, the dance begins.
  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("The socket's wings failed to unfurl.");
    return 1;
  }

  // A patient wait, like a lynx in the twilight.
  if (listen(server_fd, 5) < 0) {
    perror("The socket's ears twitched in vain.");
    return 1;
  }

  // A shimmering butterfly flutters into our presence.
  int client_fd = accept(server_fd, NULL, NULL);
  if (client_fd < 0) {
    perror("The connection withered before our eyes.");
    return 1;
  }

  // A tapestry of words, a dialogue of the absurd.
  char buffer[BUFFER_SIZE];
  while (1) {
    int bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
      perror("The words crumbled into dust.");
      break;
    } else if (bytes_received == 0) {
      printf("The butterfly's wings grew weary.\n");
      break;
    }

    // The surreal whispers of the client.
    printf("The butterfly whispers: %s\n", buffer);
    
    // A response from the depths of our dream.
    snprintf(buffer, BUFFER_SIZE, "In the realm of the absurd, where dreams collide,\nWe offer you a surreal ride.");
    if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
      perror("Our words lost their way in the cosmic void.");
      break;
    }
  }

  // The dance concludes, the connection fades.
  close(client_fd);
  close(server_fd);
}