//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MSG_LENGTH 500
#define MAX_MSGS 100
#define SURREALIST_KEYWORD "dream"
#define THRESHOLD 3

typedef struct {
    char message[MAX_MSG_LENGTH];
} Message;

void whisper_to_silence(Message *msgs, int count) {
    printf("\nThe whispers of lingering thoughts:\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(msgs[i].message, "") != 0) {
            for (char *ptr = msgs[i].message; *ptr; ptr++) {
                *ptr = tolower(*ptr); // Lowercase transformation
                if (*ptr == ' ') {
                    *ptr = '-'; // Space to dash, a surreal twist
                }
            }
            printf("\t%s\n", msgs[i].message);
        }
    }
}

int count_keywords(Message *msgs, int count) {
    int keyword_count = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(msgs[i].message, SURREALIST_KEYWORD) != NULL) {
            keyword_count++;
        }
    }
    return keyword_count;
}

void surrealist_alert(int count) {
    printf("\nQuantum feedback: You have reached the threshold of madness!\n");
    printf("Spanning across the fabric of time, %d messages bleed into one.\n", count);
}

int is_spam(Message *msgs, int count) {
    int found_keywords = count_keywords(msgs, count);
    if (found_keywords >= THRESHOLD) {
        surrealist_alert(found_keywords);
        return 1; // It's spam
    }
    return 0; // Not spam
}

void float_in_void(Message *msgs, int count) {
    printf("\nFloating gently in the void of the forgotten:\n");
    for (int i = 0; i < count; i++) {
        if (strlen(msgs[i].message) > 0) {
            printf("* %s\n", msgs[i].message);
            if (is_spam(msgs, count)) {
                printf("--> A mirage in the desert of communication!\n");
            }
        }
    }
}

int main() {
    Message messages[MAX_MSGS] = {0};
    char input[MAX_MSG_LENGTH];

    printf("Welcome to the Surrealist Spam Detection System.\n");
    printf("Enter your messages (type 'exit' to end):\n");

    int count = 0;
    while (count < MAX_MSGS) {
        printf("Message %d: ", count + 1);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        strncpy(messages[count].message, input, MAX_MSG_LENGTH);
        count++;
    }

    whisper_to_silence(messages, count);
    float_in_void(messages, count);

    return 0;
}