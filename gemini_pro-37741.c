//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

// In a realm of ethereal bytes, where whispers dance and whispers linger, a socket is born.
int main() {
    // An ephemeral portal, a gateway to the unseen, a socket descriptor is summoned.
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Socket creation failed, plunging us into darkness.");
        exit(EXIT_FAILURE);
    }

    // A celestial tapestry of addresses, where threads intertwine and paths converge.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // With a leap of faith, we connect to the celestial tapestry, traversing the ethereal void.
    if (connect(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed, leaving us adrift in the cosmic expanse.");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // A symphony of characters, a harmonious dance of bits, a message to be sent.
    char message[] = "Greetings from the realm of cosmic connections!";

    // With a gentle push, the message embarks on its ethereal journey, traversing the digital tapestry.
    ssize_t sent_bytes = send(socket_fd, message, strlen(message), 0);
    if (sent_bytes == -1) {
        perror("Message lost in hyperspace, leaving us in despair.");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // As the message echoes through the ethereal void, we listen for its celestial response.
    char response[256];
    ssize_t received_bytes = recv(socket_fd, response, sizeof(response), 0);
    if (received_bytes == -1) {
        perror("Response lost in the cosmic abyss, leaving us in silence.");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // The response echoes through our minds, a celestial melody of characters, a message from afar.
    printf("From the ethereal expanse, a response emerges: %s\n", response);

    // With a gentle touch, we seal the ethereal portal, severing our connection with the celestial tapestry.
    close(socket_fd);

    // As we bask in the afterglow of our celestial adventure, we reflect on the wonders of interconnectedness.
    return EXIT_SUCCESS;
}