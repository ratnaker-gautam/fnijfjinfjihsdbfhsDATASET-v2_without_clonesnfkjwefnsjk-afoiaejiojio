//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080

//Function to print error message and exit program
void error(char *msg)
{
    perror(msg);
    exit(1);
}

//Function to create socket and bind to port
int create_socket()
{
    int sockfd;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        error("socket failed");
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");
    listen(sockfd, 5);
    return sockfd;
}

//Function to accept connection and fork child process
void accept_connection(int sockfd)
{
    int newsockfd, childpid;
    struct sockaddr_in cli_addr;
    socklen_t clilen;
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
        error("accept failed");
    childpid = fork();
    if (childpid < 0)
        error("fork failed");
    else if (childpid > 0)
        close(newsockfd);
    else
    {
        char buffer[1024];
        bzero(buffer, sizeof(buffer));
        while (TRUE)
        {
            memset(buffer, 0, sizeof(buffer));
            int bytes_received = recv(newsockfd, buffer, sizeof(buffer), 0);
            if (bytes_received <= 0)
            {
                close(newsockfd);
                exit(0);
            }
            printf("Received message: %s\n", buffer);
            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }
}

//Main function to initialize firewall
int main()
{
    int sockfd;
    sockfd = create_socket();
    printf("Firewall listening on port %d\n", PORT);
    while (TRUE)
    {
        accept_connection(sockfd);
    }
    return 0;
}