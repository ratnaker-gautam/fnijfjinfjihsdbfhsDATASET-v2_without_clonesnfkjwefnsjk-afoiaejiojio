//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <sys/resource.h>

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, recv_len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int opt = 1;

    //Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    //Set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    //Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    //Listen for incoming connections
    listen(sockfd, 5);
    printf("The server is listening on port 8080...\n");

    while (1) {
        //Accept incoming connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        printf("New connection on socket %d\n", newsockfd);

        //Send welcome message to client
        send(newsockfd, "Welcome to the QoS monitor!\n", 27, 0);

        //Start QoS monitoring
        while (1) {
            //Receive data from client
            recv_len = recv(newsockfd, buffer, 1024, 0);
            if (recv_len <= 0) {
                break;
            }

            //Measure QoS parameters
            int jitter = 0;
            int delay = 0;
            int loss = 0;

            //TODO: Implement QoS measurement code here

            //Send QoS report to client
            sprintf(buffer, "QoS report: Jitter = %dms, Delay = %dms, Loss = %d%\n", jitter, delay, loss);
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        //Close client socket
        close(newsockfd);
    }

    return 0;
}