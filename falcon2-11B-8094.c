//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[])
{
    int serverfd, newfd;
    struct sockaddr_in address;
    struct sockaddr_in clientaddr;
    int clientlen;

    serverfd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverfd, (struct sockaddr *)&address, sizeof(address)) == -1)
    {
        printf("bind failed\n");
        exit(1);
    }

    listen(serverfd, 3);

    while (1)
    {
        clientlen = sizeof(clientaddr);
        newfd = accept(serverfd, (struct sockaddr *)&clientaddr, &clientlen);

        if (newfd < 0)
        {
            perror("accept");
            exit(1);
        }

        char buffer[1024];
        read(newfd, buffer, sizeof(buffer));

        printf("Received request: %s\n", buffer);

        char *fileName = "index.html";

        FILE *fp = fopen(fileName, "r");

        if (fp == NULL)
        {
            write(newfd, "File not found\n", 14);
            continue;
        }

        char content[1024];
        fgets(content, sizeof(content), fp);
        fclose(fp);

        write(newfd, content, strlen(content));
        close(newfd);
    }

    return 0;
}