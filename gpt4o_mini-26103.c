//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYWORDS 100
#define MAX_MESSAGE_LENGTH 1024
#define MAX_LINE_LENGTH 256
#define CONFIG_FILE "config.txt"
#define INPUT_FILE "messages.txt"

typedef struct {
    char keywords[MAX_KEYWORDS][50];
    int keyword_count;
    int sensitivity; // 1 - Low, 2 - Medium, 3 - High
} SpamDetector;

void load_config(SpamDetector *detector) {
    FILE *config = fopen(CONFIG_FILE, "r");
    if (!config) {
        fprintf(stderr, "Could not open config file.\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    detector->keyword_count = 0;
    while (fgets(line, sizeof(line), config) != NULL) {
        if (line[0] == '#') continue; // Skip comments

        if (strncmp(line, "SENSITIVITY=", 12) == 0) {
            detector->sensitivity = atoi(line + 12);
        } else {
            if (detector->keyword_count < MAX_KEYWORDS) {
                line[strcspn(line, "\n")] = '\0'; // Remove newline character
                strncpy(detector->keywords[detector->keyword_count], line, 50);
                detector->keyword_count++;
            }
        }
    }
    fclose(config);
}

int is_spam(SpamDetector *detector, const char *message) {
    int spam_count = 0;
    for (int i = 0; i < detector->keyword_count; i++) {
        if (strstr(message, detector->keywords[i]) != NULL) {
            spam_count++;
            if (detector->sensitivity == 1 && spam_count >= 1) return 1; // Low sensitivity
            if (detector->sensitivity == 2 && spam_count >= 2) return 1; // Medium sensitivity
            if (detector->sensitivity == 3 && spam_count >= 3) return 1; // High sensitivity
        }
    }
    return 0; // Not spam
}

void detect_spam(SpamDetector *detector) {
    FILE *input = fopen(INPUT_FILE, "r");
    if (!input) {
        fprintf(stderr, "Could not open messages file.\n");
        exit(EXIT_FAILURE);
    }

    char message[MAX_MESSAGE_LENGTH];
    int message_count = 0;

    while (fgets(message, sizeof(message), input)) {
        message[strcspn(message, "\n")] = '\0'; // Remove newline character

        if (is_spam(detector, message)) {
            printf("Message %d: [SPAM] %s\n", message_count + 1, message);
        } else {
            printf("Message %d: [NOT SPAM] %s\n", message_count + 1, message);
        }
        message_count++;
    }

    fclose(input);
}

int main() {
    SpamDetector detector;
    load_config(&detector);
    
    printf("Loaded configuration:\n");
    printf("Sensitivity: %d\n", detector.sensitivity);
    printf("Spam Keywords:\n");
    for (int i = 0; i < detector.keyword_count; i++) {
        printf("- %s\n", detector.keywords[i]);
    }
    
    detect_spam(&detector);

    return 0;
}