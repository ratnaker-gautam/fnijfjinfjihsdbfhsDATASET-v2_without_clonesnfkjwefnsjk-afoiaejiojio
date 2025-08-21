//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define MAX 100

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, valread, sd;
    struct sockaddr_in address;
    int opt = 1;
    char buffer[MAX];
    int addrlen = sizeof(address);

    //creating socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    //set sock opt
    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    //bind
    if (bind(listen_socket, (struct sockaddr *)&address, sizeof(address))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    //listen
    if (listen(listen_socket,5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while(TRUE)
    {
        //accept
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection Established with : %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        while(TRUE)
        {
            memset(buffer, 0, MAX);
            if ((valread = read(client_socket, buffer, sizeof(buffer))) <= 0)
            {
                if (valread == 0)
                    printf("Client Disconnected\n");
                else
                    printf("read() failed\n");

                close(client_socket);
                break;
            }

            printf("Received Data : %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("send() failed\n");
                close(client_socket);
                break;
            }
        }
    }

    close(listen_socket);

    return 0;
}