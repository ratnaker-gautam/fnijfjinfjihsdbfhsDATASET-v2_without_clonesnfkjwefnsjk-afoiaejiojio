//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.10"
#define SERVER_PORT 8080

int main()
{
    int sockfd, err, len, recvd_len;
    char buf[1024];
    struct sockaddr_in serv_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Socket creation error");
        exit(1);
    }

    // Server address setup
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    // Sending ping message
    len = sprintf(buf, "PING!");
    err = sendto(sockfd, buf, len, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (err < 0)
    {
        perror("Sending error");
        exit(1);
    }

    // Receiving ping reply
    recvd_len = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&serv_addr, NULL);
    if (recvd_len > 0)
    {
        // Print reply
        printf("Reply: %s\n", buf);
    }

    // Closing socket
    close(sockfd);

    return 0;
}