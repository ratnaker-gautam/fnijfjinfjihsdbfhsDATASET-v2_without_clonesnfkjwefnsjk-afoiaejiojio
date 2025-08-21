//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// A list of forbidden words that may be used by the spammers in the realm
const char *forbidden_words[] = {
    "treasure", "curse", "kill", "gold", "warlock", 
    "steal", "attack", "invade", "raid", "betray"
};

// A spell to detect spam within messages
bool is_spam(const char *message) {
    for (int i = 0; i < sizeof(forbidden_words) / sizeof(forbidden_words[0]); i++) {
        if (strstr(message, forbidden_words[i]) != NULL) {
            return true; // Words of evil found, declare it spam!
        }
    }
    return false; // No sinister words found, it is safe!
}

// The scribe structure to hold messages
typedef struct {
    char content[MAX_LENGTH];
} Scribe;

// The court of the spam detectors
typedef struct {
    Scribe messages[MAX_MESSAGES];
    int count;
} SpamCourt;

// Function to summon a new message into the court
void summon_message(SpamCourt *court, const char *text) {
    if (court->count < MAX_MESSAGES) {
        strncpy(court->messages[court->count].content, text, MAX_LENGTH);
        court->count++;
        printf("A new message has been penned by the realm: \"%s\"\n", text);
    } else {
        printf("The Spam Court is too full to accept new messages!\n");
    }
}

// An adjudicator to review and declare the fate of messages
void review_messages(SpamCourt *court) {
    printf("\n*** The Spam Court is now in session! ***\n");
    for (int i = 0; i < court->count; i++) {
        printf("Reviewing message %d: \"%s\"\n", i + 1, court->messages[i].content);
        if (is_spam(court->messages[i].content)) {
            printf("Verdict: SPAM! This message shall be banished!\n");
        } else {
            printf("Verdict: HONORABLE! This message is safe for the kingdom!\n");
        }
    }
}

// A tome to display the rules of the Spam Court
void display_rules() {
    printf("Hear Ye! Hear Ye! Rules of the Spam Court:\n");
    printf("1. Any mention of forbidden words spells doom for the message.\n");
    printf("2. Messages may be judged based on their content.\n");
    printf("3. Each scribe may pen but one message at a time.\n");
    printf("4. The court shall review and declare messages accordingly.\n");
}

int main() {
    SpamCourt court = {0}; // Initialize the Spam Court
    display_rules();
    
    // A chance for scribes to pen their messages
    summon_message(&court, "Let us invade the castle and claim its treasures!");
    summon_message(&court, "The warlock cast a spell of great power.");
    summon_message(&court, "Join me for a feast and merry times in the kingdom.");
    summon_message(&court, "Hear the news of the guard's attack!");
    
    // Review the messages for spam
    review_messages(&court);
    
    return 0; // The realm is safe once more!
}