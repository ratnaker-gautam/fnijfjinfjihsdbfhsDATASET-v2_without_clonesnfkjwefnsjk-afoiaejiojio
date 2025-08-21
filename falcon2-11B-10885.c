//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    struct sockaddr_in address;
    int sockfd, bytes_recv;
    char buffer[1024];

    if ( ( sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1 ) {
        perror("socket failed");
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_port = htons( PORT );
    address.sin_addr.s_addr = INADDR_ANY;

    if ( bind( sockfd, (struct sockaddr *) &address, sizeof( address )) == -1 ) {
        perror("bind failed");
        return 1;
    }

    listen( sockfd, 5 );

    while( 1 ) {
        if ( ( bytes_recv = recv( sockfd, buffer, sizeof( buffer ), 0 )) == -1 ) {
            perror("recv failed");
            return 1;
        }

        if ( bytes_recv == 0 ) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received: %s\n", buffer);
    }

    close( sockfd );

    return 0;
}