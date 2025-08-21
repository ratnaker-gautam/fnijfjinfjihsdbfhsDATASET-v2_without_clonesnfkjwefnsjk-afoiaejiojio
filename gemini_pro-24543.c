//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGES 100

struct Player {
    char name[20];
    int score;
    int messages_sent;
    int messages_received;
    struct Message* messages[MAX_MESSAGES];
};

struct Message {
    char sender[20];
    char receiver[20];
    char content[100];
};

struct MailingList {
    struct Player players[MAX_PLAYERS];
    int num_players;
    struct Message messages[MAX_MESSAGES];
    int num_messages;
};

void add_player(struct MailingList* ml, struct Player* p) {
    ml->players[ml->num_players++] = *p;
}

void add_message(struct MailingList* ml, struct Message* m) {
    ml->messages[ml->num_messages++] = *m;
}

void send_message(struct MailingList* ml, char* sender, char* receiver, char* content) {
    struct Message m;
    strcpy(m.sender, sender);
    strcpy(m.receiver, receiver);
    strcpy(m.content, content);
    add_message(ml, &m);
    ml->players[ml->num_players - 1].messages_sent++;
    ml->players[ml->num_players - 1].messages_received++;
}

void print_messages(struct MailingList* ml) {
    for (int i = 0; i < ml->num_messages; i++) {
        printf("%s -> %s: %s\n", ml->messages[i].sender, ml->messages[i].receiver, ml->messages[i].content);
    }
}

int main() {
    struct MailingList ml;
    ml.num_players = 0;
    ml.num_messages = 0;

    struct Player p1;
    strcpy(p1.name, "Alice");
    p1.score = 0;
    p1.messages_sent = 0;
    p1.messages_received = 0;
    add_player(&ml, &p1);

    struct Player p2;
    strcpy(p2.name, "Bob");
    p2.score = 0;
    p2.messages_sent = 0;
    p2.messages_received = 0;
    add_player(&ml, &p2);

    send_message(&ml, "Alice", "Bob", "Hello, Bob!");
    send_message(&ml, "Bob", "Alice", "Hello, Alice!");
    send_message(&ml, "Alice", "Bob", "How are you doing?");
    send_message(&ml, "Bob", "Alice", "I'm doing well, thanks.");

    print_messages(&ml);

    return 0;
}