//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MAX_IMAGES 10
#define IMAGE_SIZE 256

typedef struct {
    char image_name[IMAGE_SIZE];
    char correct_label[IMAGE_SIZE];
} Image;

typedef struct {
    int player_id;
    Image images[MAX_IMAGES];
    int score;
} Player;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
Player players[MAX_PLAYERS];
int game_images_count = 0;

// Function prototypes
void *player_thread(void *arg);
void initialize_images(Image *images);
void display_image(const char *image);
void classify_image(Player *player, const char *image, const char *label);
void display_scores();

int main() {
    pthread_t threads[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];
    Image game_images[MAX_IMAGES];
    
    initialize_images(game_images);
    game_images_count = MAX_IMAGES;
    
    // Create and initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].score = 0;
        memcpy(players[i].images, game_images, sizeof(game_images));
    }

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i;
        pthread_create(&threads[i], NULL, player_thread, (void *)&player_ids[i]);
    }

    // Wait for players to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Display final scores
    display_scores();
    
    return 0;
}

void initialize_images(Image *images) {
    // Populate some sample images and their correct labels
    for (int i = 0; i < MAX_IMAGES; i++) {
        snprintf(images[i].image_name, IMAGE_SIZE, "image_%d.jpg", i + 1);
        snprintf(images[i].correct_label, IMAGE_SIZE, "label_%d", (i % 3) + 1); // 3 different labels
    }
}

void *player_thread(void *arg) {
    int player_id = *(int *)arg;
    Player *player = &players[player_id];
    
    for (int i = 0; i < game_images_count; i++) {
        display_image(player->images[i].image_name);
        
        // Simulate user input for classification
        char user_input[IMAGE_SIZE];
        printf("Player %d, enter the label for %s: ", player_id, player->images[i].image_name);
        fgets(user_input, IMAGE_SIZE, stdin);
        user_input[strcspn(user_input, "\n")] = 0; // Remove newline character
        
        classify_image(player, player->images[i].image_name, user_input);
    }

    return NULL;
}

void display_image(const char *image) {
    printf("Displaying %s...\n", image);
}

void classify_image(Player *player, const char *image_name, const char *label) {
    for (int j = 0; j < game_images_count; j++) {
        if (strcmp(player->images[j].image_name, image_name) == 0) {
            pthread_mutex_lock(&mutex);
            if (strcmp(player->images[j].correct_label, label) == 0) {
                player->score++;
                printf("Correct! Player %d earns a point!\n", player->player_id);
            } else {
                printf("Incorrect! Player %d loses a point.\n", player->player_id);
            }
            pthread_mutex_unlock(&mutex);
            break;
        }
    }
}

void display_scores() {
    printf("\nFinal Scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: %d points\n", players[i].player_id, players[i].score);
    }
}