//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main()
{
    int sd, client_sd, addrlen, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd == 0)
    {
        printf("socket creation failed");
        exit(0);
    }

    puts("socket created");

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed");
        exit(0);
    }

    puts("bind done");

    listen(sd, 5);

    addrlen = sizeof(cli_addr);

    while (1)
    {
        if ((new_sd = accept(sd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0)
        {
            printf("accept failed");
            exit(0);
        }

        puts("new connection");

        send(new_sd, "Welcome to the server", strlen("Welcome to the server"), 0);

        while (1)
        {
            memset(buffer, 0, sizeof(buffer));

            if (recv(new_sd, buffer, sizeof(buffer), 0) <= 0)
            {
                printf("recv failed");
                exit(0);
            }

            printf("Received: %s", buffer);

            if (strcmp(buffer, "bye") == 0)
            {
                send(new_sd, "Goodbye", strlen("Goodbye"), 0);
                close(new_sd);
                break;
            }
        }
    }

    close(sd);

    return 0;
}