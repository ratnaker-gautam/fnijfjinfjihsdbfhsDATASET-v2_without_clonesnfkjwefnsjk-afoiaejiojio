//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: cheerful
// Hey there, let's scan some ports! 😄
  #include <stdio.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>

  // Our port scanner superhero 🦸‍♂️
  int main() {
    // Create a socket, because why not? 🤷‍♂️
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
      perror("Error creating socket: ");
      return 1;
    }

    // Set up our port scanning gear 🔧
    struct sockaddr_in server_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(1234), // 👀 we're listening on port 1234
      .sin_addr.s_addr = INADDR_ANY // 🌐 listen on all interfaces
    };

    // Bind our socket to the port we want to scan 🔒
    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
      perror("Error binding socket: ");
      return 1;
    }

    // Now, let's scan some ports! 💥
    for (int i = 1; i <= 65535; i++) {
      struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(i),
        .sin_addr.s_addr = INADDR_ANY
      };

      // Connect to the port we want to scan 🔓
      if (connect(sock, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
        // If we can't connect, it's not a service, move on! 🚪
        continue;
      }

      // If we made it this far, we found a service! 🎉
      printf("Service found on port %d! 🎉\n", i);

      // Close the connection and move on to the next port 👋
      close(sock);
    }

    // All done! 👍
    return 0;
  }