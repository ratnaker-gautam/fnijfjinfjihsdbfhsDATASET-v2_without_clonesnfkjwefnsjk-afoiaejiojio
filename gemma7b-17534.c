//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <time.h>

#define HOST "localhost"
#define PORT 8080

int main()
{
    int sockfd, n, i, status, flag = 0;
    struct sockaddr_in servaddr;
    char buf[1024];
    time_t t;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Connect to the server
    servaddr.sin_port = htons(PORT);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(HOST);
    connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Send a message to the server
    sprintf(buf, "Hello, world!");
    write(sockfd, buf, strlen(buf) + 1);

    // Receive a message from the server
    n = read(sockfd, buf, 1024);

    // Print the message from the server
    printf("%s\n", buf);

    // Close the socket
    close(sockfd);

    // Check if the server is alive
    if (n < 0)
    {
        flag = 1;
    }

    // Get the current time
    t = time(NULL);

    // Print the time and status of the server
    printf("Time: %ld\nStatus: ", t);
    if (flag)
    {
        printf("Down\n");
    }
    else
    {
        printf("Up\n");
    }

    return 0;
}