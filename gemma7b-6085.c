//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: authentic
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_IP "192.168.1.10"

int main()
{
    int sockfd, ret, send_len, recv_len;
    char send_buf[1024], recv_buf[1024];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_aton(SERVER_IP, &serv_addr.sin_addr);

    // Send a ping message
    sprintf(send_buf, "Ping");
    send_len = strlen(send_buf) + 1;
    ret = sendto(sockfd, send_buf, send_len, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret < 0)
    {
        perror("Error sending message");
        return -1;
    }

    // Receive a response
    recv_len = recvfrom(sockfd, recv_buf, 1024, 0, (struct sockaddr *)&serv_addr, NULL);
    if (recv_len < 0)
    {
        perror("Error receiving message");
        return -1;
    }

    // Print the response
    printf("Received: %s\n", recv_buf);

    // Close the socket
    close(sockfd);

    return 0;
}