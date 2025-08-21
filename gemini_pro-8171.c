//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEXT_SIZE 1000
#define TIME_LIMIT 60

char text[TEXT_SIZE];
int text_len;
int cursor_pos;
int start_time;

void print_text() {
    for (int i = 0; i < text_len; i++) {
        if (i == cursor_pos) {
            printf("█");
        } else {
            printf("%c", text[i]);
        }
    }
    printf("\n");
}

int main() {
    // Generate random text
    srand(time(NULL));
    for (int i = 0; i < TEXT_SIZE; i++) {
        text[i] = 'a' + rand() % 26;
    }
    text_len = TEXT_SIZE;

    // Start timer
    start_time = time(NULL);

    // Print instructions
    printf("Type the following text as quickly as you can:\n");
    print_text();
    printf("Press any key to start.");
    getchar();

    // Start typing test
    while (time(NULL) - start_time < TIME_LIMIT) {
        int c = getchar();
        if (c == text[cursor_pos]) {
            cursor_pos++;
            if (cursor_pos == text_len) {
                break;
            }
        }
        print_text();
    }

    // Calculate typing speed
    int time_taken = time(NULL) - start_time;
    int speed = (cursor_pos * 60) / time_taken;

    // Print results
    printf("\nYour typing speed is %d words per minute.\n", speed);

    return 0;
}