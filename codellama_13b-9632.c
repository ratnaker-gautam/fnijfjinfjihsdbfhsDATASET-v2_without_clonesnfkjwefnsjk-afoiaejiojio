//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: careful
int main() {
    int numbers[25];
    int drawn_numbers[75];
    int score[25];
    int i, j, k;

    // Initialize the numbers array
    for (i = 0; i < 25; i++) {
        numbers[i] = i + 1;
    }

    // Initialize the drawn_numbers array
    for (i = 0; i < 75; i++) {
        drawn_numbers[i] = 0;
    }

    // Initialize the score array
    for (i = 0; i < 25; i++) {
        score[i] = 0;
    }

    // Main loop
    while (1) {
        // Draw a random number
        int random_number = rand() % 75 + 1;

        // Check if the number has already been drawn
        if (drawn_numbers[random_number - 1] == 1) {
            continue;
        }

        // Mark the number as drawn
        drawn_numbers[random_number - 1] = 1;

        // Check if the number is in the numbers array
        for (i = 0; i < 25; i++) {
            if (numbers[i] == random_number) {
                score[i]++;
                break;
            }
        }

        // Print the current scores
        for (i = 0; i < 25; i++) {
            printf("%d: %d\n", i + 1, score[i]);
        }

        // Check if all the numbers have been drawn
        for (i = 0; i < 25; i++) {
            if (score[i] == 0) {
                break;
            }
        }
        if (i == 25) {
            break;
        }
    }

    // Print the final scores
    for (i = 0; i < 25; i++) {
        printf("%d: %d\n", i + 1, score[i]);
    }

    return 0;
}