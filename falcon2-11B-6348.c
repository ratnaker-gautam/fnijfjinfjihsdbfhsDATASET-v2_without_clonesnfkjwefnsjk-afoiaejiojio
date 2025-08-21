//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110

int main(int argc, char *argv[])
{
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    int n;

    // Creating socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Creating server address struct
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Binding socket to the port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Waiting for client connection
    if (listen(sockfd, 3) < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    if ((n = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&portno)) < 0)
    {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection established with client.\n");

    // Reading data from client
    char buf[1024];
    memset(buf, 0, sizeof(buf));

    printf("Enter command: ");
    fgets(buf, sizeof(buf), stdin);

    n = write(sockfd, buf, strlen(buf));
    if (n < 0)
    {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    printf("Server response:\n");
    memset(buf, 0, sizeof(buf));

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0)
    {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    printf("%s", buf);

    // Closing socket
    close(sockfd);

    return 0;
}