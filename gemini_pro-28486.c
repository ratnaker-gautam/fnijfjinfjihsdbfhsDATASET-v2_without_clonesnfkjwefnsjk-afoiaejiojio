//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int sockfd, port;
    struct sockaddr_in serv_addr;

    // Let's be surprised by a random port!
    port = rand() % 65535;

    // Whoa, look at this socket!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Oops, socket creation failed!");
        exit(EXIT_FAILURE);
    }

    // Here's our server's address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    // Let's connect to the server!
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Oh no, connection failed!");
        exit(EXIT_FAILURE);
    }

    // Now let's send a message to the server
    char message[] = "Hello from the surprise port!";
    if (send(sockfd, message, sizeof(message), 0) < 0)
    {
        perror("Oops, message sending failed!");
        exit(EXIT_FAILURE);
    }

    // And finally, let's close the socket
    close(sockfd);

    // Tada! Our surprise port scanner is complete!
    printf("Wow, the secret port is %d!\n", port);
    return 0;
}