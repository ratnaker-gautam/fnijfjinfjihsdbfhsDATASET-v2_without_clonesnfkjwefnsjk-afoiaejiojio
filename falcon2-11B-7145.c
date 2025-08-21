//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

// Define the thread function
void *player_thread(void *args) {
    int *player_id = (int *)args;
    int player_num = *player_id;
    int turn = 0;

    // Play the game
    printf("Player %d's turn!\n", player_num);
    while (turn < 5) {
        // Roll the dice
        int roll = rand() % 6 + 1;
        printf("Player %d rolled %d\n", player_num, roll);

        // Check for a double
        if (roll == 1) {
            turn = 6; // Player loses their turn
            printf("Player %d rolled a 1, lost their turn!\n", player_num);
        } else if (roll == 6) {
            turn = 10; // Player wins the game
            printf("Player %d rolled a 6, won the game!\n", player_num);
            break;
        }

        // Move the player on the board
        int board[6][2];
        int position = roll - 1;
        if (position < 0) {
            position = 0;
        }
        board[position][0] = player_num;
        board[position][1] = roll;

        // Move to the next player
        turn++;
        if (turn == 5) {
            turn = 1;
        }
    }

    return NULL;
}

// Define the main function
int main() {
    pthread_t threads[2];
    int player_num[2] = {1, 2};
    int player_id[2] = {&player_num[0], &player_num[1]};

    // Start the threads
    pthread_create(&threads[0], NULL, player_thread, (void *)player_id[0]);
    pthread_create(&threads[1], NULL, player_thread, (void *)player_id[1]);

    // Wait for the threads to finish
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    return 0;
}