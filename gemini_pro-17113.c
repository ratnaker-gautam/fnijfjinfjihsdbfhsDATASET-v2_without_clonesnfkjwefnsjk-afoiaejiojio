//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A playful greeting to welcome users
void greet() {
    printf("Howdy there, spam hunters! Welcome aboard the Spam-Busting Express!\n");
    printf("Let's sort out the good from the bad, one message at a time!\n");
}

// A helper function to determine if a word is present in a string
int is_present(char *str, char *word) {
    char *ptr = strstr(str, word);
    return (ptr != NULL);
}

// A list of common spam trigger words
char *spam_words[] = {
    "FREE", "URGENT", "WIN", "MILLIONS", "GUARANTEED",
    "CLICK HERE", "SUBSCRIBE NOW", "LIMITED TIME", "ACT NOW", "DON'T MISS OUT"
};

// A function to analyze a message for potential spamminess
int analyze_message(char *message) {
    int spam_score = 0;
    for (int i = 0; i < 10; i++) {
        if (is_present(message, spam_words[i])) {
            spam_score += 10;
        }
    }
    return spam_score;
}

// A function to generate a playful spam verdict
char *generate_verdict(int spam_score) {
    if (spam_score >= 50) {
        return "SPAM ALERT: That message is as spammy as a can of tuna!";
    } else if (spam_score >= 25) {
        return "Caution: This message is on the fishy side. Proceed with caution!";
    } else {
        return "All clear! This message looks like a genuine message from a friend.";
    }
}

int main() {
    greet();

    // Get the user's input
    char message[1024];
    printf("Paste your message below:\n");
    fgets(message, sizeof(message), stdin);

    // Analyze the message for spamminess
    int spam_score = analyze_message(message);

    // Generate a playful spam verdict
    char *verdict = generate_verdict(spam_score);

    // Display the verdict to the user
    printf("\nYour verdict:\n%s\n", verdict);

    return 0;
}