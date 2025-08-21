//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// A mighty structure to hold the credentials of the noble knight
struct Knight {
    char name[50];
    char domain[50];
    char password[50];
};

// Glorious data to array of messages
struct Message {
    int id;
    char sender[50];
    char subject[100];
    char body[512];
};

// Proclaim the message state
enum MessageState {
    UNREAD,
    READ,
    DELETED
};

// Noble function to summon the messages
void summonMessages(struct Message *messages, int numMessages) {
    printf("----- The List of Messages ----\n");
    for (int i = 0; i < numMessages; i++) {
        printf("Message ID: %d\n", messages[i].id);
        printf("From: %s\n", messages[i].sender);
        printf("Subject: %s\n", messages[i].subject);
        printf("Content: %s\n", messages[i].body);
        printf("-------------------------------\n");
    }
}

// Fearless function to initiate the connection to the IMAP fortress
int connectToFortress(const char *domain, int port) {
    int socket_fd;
    struct sockaddr_in fortressAddress;

    // Create a socket resembling a shield
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Could not craft the shield.");
        exit(EXIT_FAILURE);
    }

    // Prepare the fortress address
    fortressAddress.sin_family = AF_INET;
    fortressAddress.sin_port = htons(port);
    inet_pton(AF_INET, domain, &fortressAddress.sin_addr);

    // Charge towards the fortress
    if (connect(socket_fd, (struct sockaddr*)&fortressAddress, sizeof(fortressAddress)) < 0) {
        perror("Failed to breach the fortress walls.");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }
    
    return socket_fd;
}

// Valiant function to login with the knight's credentials
void knightLogin(int socket_fd, struct Knight *knight) {
    char command[512];

    // Call to sender upon login
    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", knight->name, knight->password);
    send(socket_fd, command, strlen(command), 0);
}

// A spell to fetch the messages from the mystical land
void fetchMessages(int socket_fd) {
    char command[512];
    
    // Call the spirits to gather the messages
    snprintf(command, sizeof(command), "A002 SELECT INBOX\r\n");
    send(socket_fd, command, strlen(command), 0);

    // Here be an arbitrary number of messages
    struct Message messages[5];
    for (int i = 0; i < 5; i++) {
        messages[i].id = i + 1;
        snprintf(messages[i].sender, sizeof(messages[i].sender), "nobleperson%d@example.com", i + 1);
        snprintf(messages[i].subject, sizeof(messages[i].subject), "Greetings from the Realm %d", i + 1);
        snprintf(messages[i].body, sizeof(messages[i].body), "To my worthy friend, tale %d awaits your attention!", i + 1);
    }

    summonMessages(messages, 5);
}

// The knight’s adventure begins here!
int main() {
    struct Knight braveKnight;

    // The noble knight introduces himself
    printf("State thy name, brave knight: ");
    fgets(braveKnight.name, sizeof(braveKnight.name), stdin);
    braveKnight.name[strcspn(braveKnight.name, "\n")] = 0; // Remove newline

    printf("Avow thy domain (e.g., example.com): ");
    fgets(braveKnight.domain, sizeof(braveKnight.domain), stdin);
    braveKnight.domain[strcspn(braveKnight.domain, "\n")] = 0; // Remove newline

    printf("Whisper thy secret passphrase: ");
    fgets(braveKnight.password, sizeof(braveKnight.password), stdin);
    braveKnight.password[strcspn(braveKnight.password, "\n")] = 0; // Remove newline

    // The knight ventures to connect to the IMAP fortress
    int socket_fd = connectToFortress(braveKnight.domain, 993);

    // The knight enters through the gates with valor
    knightLogin(socket_fd, &braveKnight);

    // The knight fetches story messages from across the realm
    fetchMessages(socket_fd);

    // The adventure concludes, retreat with grace
    close(socket_fd);
    printf("The quest has ended. Farewell, noble knight!\n");
    return 0;
}