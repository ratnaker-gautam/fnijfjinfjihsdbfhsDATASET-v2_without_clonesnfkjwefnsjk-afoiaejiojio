//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 256
#define SPLENDOR 3
#define CHAOS 2
#define SERENITY 1
#define TENSION -1
#define MELANCHOLY -2

const char *whimsical_words[] = {
    "sunshine", "moonbeams", "gloom", "laughter", "serpent", 
    "rainbows", "whispers", "thunderstorm", "dream", "shadow"
};

int calculate_sentiment(const char *phrase) {
    int score = 0;
    char *token = strtok(strdup(phrase), " ");

    while (token != NULL) {
        for (int i = 0; i < sizeof(whimsical_words) / sizeof(whimsical_words[0]); i++) {
            if (strstr(token, whimsical_words[i]) != NULL) {
                if (i % 2 == 0) { // Even index words are positive
                    score += (i % 3) + 1; // 1, 2, or 3 for every even indexed word
                } else { // Odd index words are negative
                    score -= (i % 3) + 1; // -1, -2, or -3 for every odd indexed word
                }
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

void paint_the_score(int score) {
    if (score > 0) {
        printf("The sentiment dances jubilantly! Score: %d\n", score);
    } else if (score < 0) {
        printf("A shadow looms over the joyous hearts. Score: %d\n", score);
    } else {
        printf("An eerie silence blankets the atmosphere. Score: %d\n", score);
    }
}

void collect_ether(const char *whimsical_phrase) {
    if (strlen(whimsical_phrase) > MAX_LENGTH) {
        printf("A rogue comet has exceeded the celestial bounds!\n");
        return;
    }

    printf("Whimsical Input: \"%s\"\n", whimsical_phrase);
    int sentiment = calculate_sentiment(whimsical_phrase);
    paint_the_score(sentiment);
}

int main() {
    printf("Welcome to the Galactic Sentiment Analyzer!\n");
    printf("Whispers of words shall reveal the hidden feelings.\n");
    
    char celestial_phrase[MAX_LENGTH];
    while (1) {
        printf("Enter a cosmic phrase (or type 'exit' to dissolve into the void): ");
        fgets(celestial_phrase, MAX_LENGTH, stdin);
        celestial_phrase[strcspn(celestial_phrase, "\n")] = 0; // Remove newline

        if (strcmp(celestial_phrase, "exit") == 0) {
            printf("The stars bid you farewell...\n");
            break;
        }

        collect_ether(celestial_phrase);
    }

    return 0;
}