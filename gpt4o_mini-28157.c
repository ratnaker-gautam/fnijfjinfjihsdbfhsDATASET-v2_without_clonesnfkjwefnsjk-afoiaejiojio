//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MESSAGE_LIMIT 10
#define WORD_LENGTH 20

typedef struct {
    char username[20];
    char messages[MESSAGE_LIMIT][100];
    int messageCount;
} User;

typedef struct {
    User users[50]; // Maximum of 50 users
    int userCount;
} Chatroom;

void initializeChatroom(Chatroom *chat) {
    chat->userCount = 0;
}

void addUser(Chatroom *chat, const char *username) {
    if (chat->userCount >= 50) {
        printf("Chatroom full, cannot add more users!\n");
        return;
    }
    strcpy(chat->users[chat->userCount].username, username);
    chat->users[chat->userCount].messageCount = 0;
    chat->userCount++;
}

void addMessage(Chatroom *chat, const char *username, const char *message) {
    for (int i = 0; i < chat->userCount; i++) {
        if (strcmp(chat->users[i].username, username) == 0) {
            if (chat->users[i].messageCount >= MESSAGE_LIMIT) {
                printf("User %s has reached the limit of messages!\n", username);
                return;
            }
            strcpy(chat->users[i].messages[chat->users[i].messageCount], message);
            chat->users[i].messageCount++;
            printf("Message added for %s: %s\n", username, message);
            return;
        }
    }
    printf("User %s not found!\n", username);
}

int isSpam(const char *message) {
    char forbiddenWords[5][WORD_LENGTH] = {"spam", "cheap", "buy now", "limited offer", "click here"};
    char *token;
    char *msgCopy = strdup(message); // Duplicate the message for tokenization
    int score = 0;

    token = strtok(msgCopy, " ");
    while (token != NULL) {
        for (int i = 0; i < 5; i++) {
            if (strcasecmp(token, forbiddenWords[i]) == 0) {
                score++;
            }
        }
        token = strtok(NULL, " ");
    }
    free(msgCopy);
    return (score >= 2); // if two or more forbidden words, it's spam
}

void analyzeMessages(Chatroom *chat) {
    for (int i = 0; i < chat->userCount; i++) {
        User *user = &chat->users[i];
        printf("Analyzing messages for user: %s\n", user->username);
        for (int j = 0; j < user->messageCount; j++) {
            if (isSpam(user->messages[j])) {
                printf("Warning: Message detected as spam: %s\n", user->messages[j]);
            }
        }
    }
}

int main() {
    Chatroom chat;
    initializeChatroom(&chat);
    
    addUser(&chat, "Alice");
    addUser(&chat, "Bob");
    
    addMessage(&chat, "Alice", "Hurry up and buy now!");
    addMessage(&chat, "Bob", "This is a limited offer.");
    addMessage(&chat, "Alice", "Click here for cheap prices.");
    addMessage(&chat, "Bob", "See you later!");
    addMessage(&chat, "Alice", "Don't miss out on this deal.");
    addMessage(&chat, "Bob", "Let's have some fun!");

    // Adding spammy message to fill user's message count
    for (int i = 0; i < 10; i++) {
        addMessage(&chat, "Alice", "This will change your life, buy now!");
    }

    analyzeMessages(&chat);
    
    return 0;
}