//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 5555

void *receive_thread(void *arg)
{
    int sock = *(int *)arg;
    char buffer[1024];
    while (1)
    {
        memset(buffer, 0, sizeof(buffer));
        int len = recv(sock, buffer, sizeof(buffer), 0);
        if (len < 0)
        {
            perror("Error receiving data");
            break;
        }
        else if (len == 0)
        {
            printf("Connection closed by server\n");
            break;
        }
        else
        {
            printf("Received data: %s\n", buffer);
        }
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage: %s <IP address> <command>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    char *command = argv[2];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, ip_address, &serv_addr.sin_addr) <= 0)
    {
        perror("Error converting IP address");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    printf("Connected to server at %s:%d\n", ip_address, PORT);

    pthread_t thread;
    pthread_create(&thread, NULL, receive_thread, &sock);

    while (1)
    {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        snprintf(buffer, sizeof(buffer), "%s\n", command);
        int len = send(sock, buffer, strlen(buffer), 0);
        if (len < 0)
        {
            perror("Error sending data");
            break;
        }
        else if (len == 0)
        {
            printf("Connection closed by server\n");
            break;
        }
        else
        {
            printf("Sent data: %s\n", buffer);
        }
        sleep(1);
    }

    pthread_join(thread, NULL);
    close(sock);
    return 0;
}