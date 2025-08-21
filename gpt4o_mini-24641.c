//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define BUFFER_SIZE 256

// Global variables
char input_text[] = "The quick brown fox jumps over the lazy dog.";
char user_input[BUFFER_SIZE];
int timer_running = 1;

// Function to read characters asynchronously
char getch() {
    struct termios oldt, newt;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}

// Countdown timer function
void* countdown_timer(void* arg) {
    int seconds = *(int*)arg;
    while (seconds > 0 && timer_running) {
        printf("\rTime left: %d seconds ", seconds);
        fflush(stdout);
        sleep(1);
        seconds--;
    }
    timer_running = 0;
    printf("\n");
    return NULL;
}

// Function to get user input
void get_user_input() {
    int i = 0;
    char ch;
    printf("Typing Speed Test! Type the following:\n%s\n\n", input_text);
    printf("Start typing: ");
    
    while (timer_running && i < strlen(input_text)) {
        ch = getch();
        if (ch == '\n') {
            user_input[i] = '\0'; // Null-terminate string
            break;
        }
        user_input[i] = ch;
        i++;

        // Display typed character
        printf("%c", ch);
    }
    user_input[i] = '\0'; // Null-terminate string
    timer_running = 0; // Stop the timer after input
}

// Function to calculate typing speed
void calculate_speed(int duration) {
    int word_count = 0;
    char *word = strtok(user_input, " ");
    while (word != NULL) {
        word_count++;
        word = strtok(NULL, " ");
    }
    // Speed: words per minute
    float speed = (word_count / (float)duration) * 60.0;
    printf("Your typing speed: %.2f words per minute.\n", speed);
}

int main() {
    pthread_t timer_thread;
    int duration = 30; // Test for 30 seconds

    // Start countdown timer
    pthread_create(&timer_thread, NULL, countdown_timer, &duration);

    // Capture user input
    get_user_input();

    // Wait for the timer to complete
    pthread_join(timer_thread, NULL);

    // Calculate typing speed
    int actual_duration = duration - (duration - 30); // Assuming all time was used
    calculate_speed(actual_duration);
    
    // Show results
    if (strcmp(user_input, input_text) == 0) {
        printf("Congratulations! You typed it correctly.\n");
    } else {
        printf("Oops! You made mistakes.\n");
    }

    return 0;
}