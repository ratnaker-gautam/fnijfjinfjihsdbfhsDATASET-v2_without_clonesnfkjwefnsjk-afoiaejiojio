//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <time.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    // Two warring factions - Team Red and Team Blue
    int team_red_socket, team_blue_socket;
    struct sockaddr_in server_address, team_red_address, team_blue_address;

    // Create sockets for each team
    team_red_socket = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    team_blue_socket = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));

    // Define server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    // Define team red address
    team_red_address.sin_family = AF_INET;
    team_red_address.sin_port = htons(SERVER_PORT);
    team_red_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Define team blue address
    team_blue_address.sin_family = AF_INET;
    team_blue_address.sin_port = htons(SERVER_PORT);
    team_blue_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // Connect sockets
    connect(team_red_socket, (struct sockaddr *)&team_red_address, sizeof(team_red_address));
    connect(team_blue_socket, (struct sockaddr *)&team_blue_address, sizeof(team_blue_address));

    // QoS Monitor - Round Robin fashion
    int round_robin = 0;

    // Monitor loop
    while (1)
    {
        // Team Red sends QoS data
        if (round_robin % 2 == 0)
        {
            char buffer[BUFFER_SIZE];
            sprintf(buffer, "Team Red QoS Data: %d", rand() % 10);
            send(team_blue_socket, buffer, BUFFER_SIZE, 0);
        }

        // Team Blue sends QoS data
        else
        {
            char buffer[BUFFER_SIZE];
            sprintf(buffer, "Team Blue QoS Data: %d", rand() % 10);
            send(team_red_socket, buffer, BUFFER_SIZE, 0);
        }

        round_robin++;

        // Sleep for a bit
        sleep(1);
    }

    // Close sockets
    close(team_red_socket);
    close(team_blue_socket);

    return 0;
}