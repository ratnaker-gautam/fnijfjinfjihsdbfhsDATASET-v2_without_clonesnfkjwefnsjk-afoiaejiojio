//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_IMAGES 10
#define MAX_IMAGE_SIZE 1000000

struct player {
    char name[20];
    int score;
    int images[MAX_IMAGES];
    int num_images;
};

struct image {
    char name[20];
    int size;
    char data[MAX_IMAGE_SIZE];
};

int main() {
    // Initialize the players
    struct player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
        players[i].num_images = 0;
    }

    // Initialize the images
    struct image images[MAX_IMAGES];
    for (int i = 0; i < MAX_IMAGES; i++) {
        strcpy(images[i].name, "");
        images[i].size = 0;
        for (int j = 0; j < MAX_IMAGE_SIZE; j++) {
            images[i].data[j] = 0;
        }
    }

    // Get the number of players
    int num_players;
    printf("Enter the number of players (1-%d): ", MAX_PLAYERS);
    scanf("%d", &num_players);

    // Get the names of the players
    for (int i = 0; i < num_players; i++) {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }

    // Get the images
    int num_images;
    printf("Enter the number of images (1-%d): ", MAX_IMAGES);
    scanf("%d", &num_images);

    for (int i = 0; i < num_images; i++) {
        printf("Enter the name of image %d: ", i + 1);
        scanf("%s", images[i].name);

        // Get the size of the image
        FILE *fp = fopen(images[i].name, "rb");
        if (fp == NULL) {
            printf("Error opening image %s\n", images[i].name);
            return 1;
        }

        fseek(fp, 0, SEEK_END);
        images[i].size = ftell(fp);
        fseek(fp, 0, SEEK_SET);

        // Read the image data
        fread(images[i].data, 1, images[i].size, fp);
        fclose(fp);
    }

    // Play the game
    int current_player = 0;
    while (1) {
        // Get the current player's name
        char *current_player_name = players[current_player].name;

        // Print the current player's score
        printf("%s's score: %d\n", current_player_name, players[current_player].score);

        // Print the list of images
        for (int i = 0; i < num_images; i++) {
            printf("%d. %s (%d bytes)\n", i + 1, images[i].name, images[i].size);
        }

        // Get the player's choice
        int choice;
        printf("%s, choose an image to hide a message in (1-%d): ", current_player_name, num_images);
        scanf("%d", &choice);

        // Get the message to hide
        char message[100];
        printf("%s, enter a message to hide (max 100 characters): ", current_player_name);
        scanf(" %[^\n]%*c", message);

        // Hide the message in the image
        for (int i = 0; i < strlen(message); i++) {
            images[choice - 1].data[i] = images[choice - 1].data[i] ^ message[i];
        }

        // Update the player's score
        players[current_player].score += strlen(message);

        // Switch to the next player
        current_player++;
        if (current_player == num_players) {
            current_player = 0;
        }
    }

    return 0;
}