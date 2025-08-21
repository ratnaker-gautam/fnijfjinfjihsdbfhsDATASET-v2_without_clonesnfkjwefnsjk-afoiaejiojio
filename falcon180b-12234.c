//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<string.h>
#include<ctype.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd, valread, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0)
    {
        printf("Error in socket creation\n");
        exit(1);
    }

    puts("Socket created");

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;

    serv_addr.sin_addr.s_addr = INADDR_ANY;

    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error in binding\n");
        close(listen_fd);
        exit(1);
    }

    puts("Binding done");

    if (listen(listen_fd, 5) < 0)
    {
        printf("Error in listening\n");
        close(listen_fd);
        exit(1);
    }

    puts("Listening...");

    while (1)
    {
        sd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (sd < 0)
        {
            printf("Error in accept\n");
            exit(1);
        }

        puts("Connection accepted");

        send(sd, "SERVER: Welcome to the chat server\n", strlen("SERVER: Welcome to the chat server\n"), 0);

        while (1)
        {
            memset(buffer, 0, sizeof(buffer));

            if ((valread = read(sd, buffer, sizeof(buffer))) == 0)
            {
                printf("Client disconnected\n");
                close(sd);
                break;
            }

            printf("Client message: %s", buffer);

            send(sd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}