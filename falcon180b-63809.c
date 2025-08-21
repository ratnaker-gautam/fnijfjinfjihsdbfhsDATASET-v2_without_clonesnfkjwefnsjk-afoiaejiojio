//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: automated
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include<string.h>

#define SIZE 50
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} player_t;

void generate_random_name(char* name) {
    const char* vowels = "aeiouAEIOU";
    const char* consonants = "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";
    name[0] = consonants[rand() % strlen(consonants)];
    name[1] = vowels[rand() % strlen(vowels)];
    name[2] = consonants[rand() % strlen(consonants)];
    name[3] = vowels[rand() % strlen(vowels)];
    name[4] = consonants[rand() % strlen(consonants)];
    name[5] = '\0';
}

void generate_random_players(player_t players[]) {
    for (int i = 0; i < SIZE; i++) {
        generate_random_name(players[i].name);
        players[i].score = rand() % 100;
    }
}

void print_players(player_t players[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void sort_players(player_t players[]) {
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (players[j].score < players[j + 1].score) {
                player_t temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    player_t players[SIZE];
    generate_random_players(players);
    printf("Before sorting:\n");
    print_players(players);
    sort_players(players);
    printf("\nAfter sorting:\n");
    print_players(players);
    return 0;
}