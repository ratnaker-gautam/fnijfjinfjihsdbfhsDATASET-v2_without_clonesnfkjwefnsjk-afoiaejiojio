//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, client_len, addrlen, numbytes, i = 0;
    char buffer[MAX];
    struct sockaddr_in server_addr, client_addr;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1)
    {
        printf("\n Socket creation failed \n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (SA*)&server_addr, sizeof(server_addr))<0)
    {
        printf("\n Bind failed \n");
        exit(0);
    }

    if(listen(listen_socket, 5)<0)
    {
        printf("\n Listen failed \n");
        exit(0);
    }

    while(1)
    {
        client_len = sizeof(client_addr);
        client_socket = accept(listen_socket, (SA*)&client_addr, &client_len);

        if(client_socket < 0)
        {
            printf("\n Accept failed \n");
            exit(0);
        }

        printf("\n Connection accepted \n");

        while(1)
        {
            memset(buffer, '\0', MAX);
            numbytes = recv(client_socket, buffer, MAX, 0);

            if(numbytes <= 0)
            {
                printf("\n Disconnected \n");
                break;
            }

            printf("\n Message received : %s", buffer);

            if(strcmp(buffer, "ON") == 0)
            {
                system("sudo /sbin/ifconfig eth0 up");
                system("sudo /sbin/route add default gw 192.168.1.1");
            }

            else if(strcmp(buffer, "OFF") == 0)
            {
                system("sudo /sbin/ifconfig eth0 down");
                system("sudo /sbin/route del default gw 192.168.1.1");
            }

            else
            {
                send(client_socket, "Invalid command", strlen("Invalid command"), 0);
            }
        }

        close(client_socket);
    }

    return 0;
}