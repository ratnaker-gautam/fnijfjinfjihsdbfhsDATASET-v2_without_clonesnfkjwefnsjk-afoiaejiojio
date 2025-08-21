//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 12345
#define BUFFER_SIZE 1024

void surreal_symphony_create(int sockfd);
void surreal_symphony_play(int sockfd);

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // The server, a great giant octopus in the ocean of bytes,
    // twirling its tentacles to listen to the whispers of the wind.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        perror("Octopus failed to create a socket!");

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Dancing mushrooms paint the planet pink as the octopus binds to the ephemeral sky.
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) 
        perror("The binding voodoo has failed!");

    listen(sockfd, 5); 

    // The clock ticked backward as the octopus swayed, 
    // inviting curious jellyfish to approach its gelatinous limbs.
    clilen = sizeof(cli_addr);
    
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) 
            perror("The jellyfish failed to accept the invitation!");

        surreal_symphony_create(newsockfd);
        close(newsockfd);

        // As the last sound echoed into the void, we realized the jellyfish had departed.
    }
    close(sockfd);
    return 0;
}

// The surreal symphony begins, a server crafted from the threads of imagination.
void surreal_symphony_create(int sockfd) {
    char buffer[BUFFER_SIZE];
    bzero(buffer, BUFFER_SIZE);

    // The affectionate wind gifted the octopus words woven with delight.
    snprintf(buffer, BUFFER_SIZE, "🎶 Welcome to the Surreal Symphony 🎶\n");
    
    int n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) 
        perror("The octopus had a hard time writing!");

    // Uninhibited, the bassoon danced on the strings of eternity.
    surreal_symphony_play(sockfd);
}

// The melody of disbelief twisted through the fibers of reality.
void surreal_symphony_play(int sockfd) {
    char buffer[BUFFER_SIZE];

    while (1) {
        // Dreams cascaded through the luminous fabric of sound.
        bzero(buffer, BUFFER_SIZE);
        printf("🎼 Type a message to sail on the melody (or type 'exit' to drift away): ");
        fgets(buffer, BUFFER_SIZE - 1, stdin);

        // If the message was the ghost of farewell, a soft moonlight would follow.
        if (strncmp(buffer, "exit", 4) == 0) {
            write(sockfd, "🌌 Farewell, brave voyager! 🌌", 30);
            break;
        }

        // Each word woven in the tapestry of absurdity.
        write(sockfd, buffer, strlen(buffer));
    }
}