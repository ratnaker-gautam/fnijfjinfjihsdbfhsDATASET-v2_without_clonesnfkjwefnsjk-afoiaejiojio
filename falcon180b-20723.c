//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_FORTUNES 100

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    char text[100];
} Fortune;

Player players[MAX_PLAYERS];
Fortune fortunes[MAX_FORTUNES];
int num_players;
int num_fortunes;

void init() {
    srand(time(NULL));
    num_players = 0;
    num_fortunes = 0;
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Too many players!\n");
        return;
    }
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void add_fortune(char* text) {
    if (num_fortunes >= MAX_FORTUNES) {
        printf("Too many fortunes!\n");
        return;
    }
    strcpy(fortunes[num_fortunes].text, text);
    num_fortunes++;
}

void print_fortunes() {
    int i;
    for (i = 0; i < num_fortunes; i++) {
        printf("%s\n", fortunes[i].text);
    }
}

int main() {
    init();
    int choice;
    while (1) {
        printf("1. Add player\n2. Add fortune\n3. Print fortunes\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char name[20];
            printf("Enter player name: ");
            scanf("%s", name);
            add_player(name);
            break;
        case 2:
            char text[100];
            printf("Enter fortune text: ");
            scanf("%s", text);
            add_fortune(text);
            break;
        case 3:
            print_fortunes();
            break;
        case 4:
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}