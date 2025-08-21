//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define SERVER "speedtest.net"

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    char *message = "GET /speedtest.php HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    double start_time, end_time;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Socket creation failed\n");
        exit(0);
    }

    // set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Connection failed\n");
        exit(0);
    }

    // send request
    send(sockfd, message, strlen(message), 0);

    // receive response
    while ((valread = read(sockfd, buffer, 1024)) > 0)
    {
        buffer[valread] = '\0';
        printf("%s", buffer);
    }

    // close connection
    close(sockfd);

    // calculate time taken
    start_time = clock();
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0)
    {
        printf("Socket creation failed\n");
        exit(0);
    }

    clilen = sizeof(cli_addr);
    getsockname(sd, (struct sockaddr *)&cli_addr, &clilen);

    end_time = clock();
    double time_taken = (end_time - start_time) / (double)CLOCKS_PER_SEC;

    // print internet speed
    printf("Internet Speed: %.2f Mbps\n", (double)valread / time_taken);

    close(sd);
    return 0;
}