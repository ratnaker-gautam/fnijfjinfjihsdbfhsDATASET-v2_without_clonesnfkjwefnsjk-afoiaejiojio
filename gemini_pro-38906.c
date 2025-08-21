//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: immersive
// Let's embark on a virtual odyssey, where messages traverse a vast cyber sea.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  socklen_t client_address_length;
  char buffer[BUFFER_SIZE];

  // Forge the mystical server vessel.
  if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    printf("The ethereal depths of the server socket remain shrouded in silence.\n");
    exit(1);
  }

  // Define the server's ethereal coordinates.
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the server to its cosmic abode.
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    printf("The server's anchor cannot find solace in these ethereal waters.\n");
    exit(1);
  }

  // Prepare the server to receive whispers from the deep.
  if (listen(server_socket, 5) == -1) {
    printf("The server's ears are deaf to the murmuring waves of clients.\n");
    exit(1);
  }

  while (1) {
    // A client's whispers echo through the cyber sea.
    client_address_length = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      printf("A phantom client's plea is lost in the void.\n");
      continue;
    }

    // Translate the client's ethereal whispers into земные слова.
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
      printf("The voices of the deep are muffled, their words obscured.\n");
    } else {
      // Unveil the client's secrets.
      printf("A voice emerges from the depths: %s\n", buffer);

      // Craft a gentle reply, a beacon in the vast expanse.
      strcpy(buffer, "Thy message has reached its destination, intrepid traveler.");
      send(client_socket, buffer, strlen(buffer), 0);
    }

    // Sever the ethereal bond with the client.
    close(client_socket);
  }

  // As the celestial tapestry of the day dims, bid farewell to the server's presence.
  close(server_socket);
  return 0;
}