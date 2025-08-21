//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Oh my, a surprise! We're going to make a socket!
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Woah, it worked! Now let's bind it to an address.
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        perror("Oops, binding failed!");
        exit(1);
    }

    // Holy smokes! Now we're listening for connections.
    if (listen(sockfd, 5) != 0) {
        perror("Uh-oh, failed to listen!");
        exit(1);
    }

    // Oh snap, a client connected!
    int connfd = accept(sockfd, NULL, NULL);

    // Wow, we can read from the client!
    char buffer[1024];
    int n = read(connfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Oops, reading failed!");
        exit(1);
    }

    // Hey, the client sent something!
    printf("Message from the client: %s\n", buffer);

    // Let's write back to the client to say hello.
    char response[] = "Hello from the server!";
    if (write(connfd, response, strlen(response)) < 0) {
        perror("Oops, writing failed!");
        exit(1);
    }

    // Looks like we're done. Time to close the connection and the socket.
    close(connfd);
    close(sockfd);

    // Whew, that was a wild ride!
    return 0;
}