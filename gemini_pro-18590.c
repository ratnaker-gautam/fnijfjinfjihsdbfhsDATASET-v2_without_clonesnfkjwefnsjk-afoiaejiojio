//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    // Let's create our super cool socket!
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Oops, our super cool socket didn't happen!");
        return EXIT_FAILURE;
    }
    
    // Now, let's get our awesome server's address ready!
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Oh no, we couldn't find our awesome server!");
        return EXIT_FAILURE;
    }
    
    // It's time to connect to our fantastic server!
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Boohoo, we couldn't connect to our awesome server!");
        return EXIT_FAILURE;
    }
    
    // Let's have some fun and send a message!
    char *message = "Hello, world! We are so happy to be here!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Oops, our message didn't get sent!");
        return EXIT_FAILURE;
    }
    
    // Now, let's listen for a response from our wonderful server!
    char buffer[1024] = {0};
    int n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Oh no, we couldn't hear our server's response!");
        return EXIT_FAILURE;
    }
    
    // Yay! We got a response from our server! Let's show it off!
    printf("Our awesome server says: %s\n", buffer);
    
    // We're done playing, so we should clean up our toys!
    close(sockfd);
    
    return EXIT_SUCCESS;
}