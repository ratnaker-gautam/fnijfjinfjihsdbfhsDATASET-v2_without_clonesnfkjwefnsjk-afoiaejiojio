//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_USERS 5
#define MAX_BOOKS 10
#define BOOK_TITLE_LEN 100

typedef struct {
    char title[BOOK_TITLE_LEN];
    int available;
} Book;

typedef struct {
    char username[50];
    int currentBookIndex;
} User;

Book library[MAX_BOOKS];
User users[MAX_USERS];
int userCount = 0;
pthread_mutex_t lock;

void initializeLibrary() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        snprintf(library[i].title, BOOK_TITLE_LEN, "Book %d", i + 1);
        library[i].available = 1; // all books are available initially
    }
}

void* userInteraction(void* arg) {
    User* user = (User*) arg;
    char command[10];
    
    while (1) {
        printf("%s, enter command (read/exit): ", user->username);
        scanf("%s", command);

        if (strcmp(command, "read") == 0) {
            pthread_mutex_lock(&lock);
            if (library[user->currentBookIndex].available) {
                library[user->currentBookIndex].available = 0; // mark book as read
                printf("%s is reading '%s'\n", user->username, library[user->currentBookIndex].title);
            } else {
                printf("Sorry, '%s' is currently unavailable.\n", library[user->currentBookIndex].title);
            }
            pthread_mutex_unlock(&lock);
        } else if (strcmp(command, "exit") == 0) {
            printf("%s has left the reading session.\n", user->username);
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    return NULL;
}

void* selectBook(void* arg) {
    User* user = (User*) arg;

    while (1) {
        printf("%s, choose a book number (1-%d): ", user->username, MAX_BOOKS);
        int choice;
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= MAX_BOOKS) {
            user->currentBookIndex = choice - 1;
            printf("%s has selected '%s'\n", user->username, library[user->currentBookIndex].title);
            break;
        } else {
            printf("Invalid choice. Please select a valid book number.\n");
        }
    }
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_USERS];
    initializeLibrary();
    pthread_mutex_init(&lock, NULL);
    
    while (userCount < MAX_USERS) {
        printf("Enter username for user %d: ", userCount + 1);
        scanf("%s", users[userCount].username);
        users[userCount].currentBookIndex = 0; // Default selection
        
        selectBook(&users[userCount]);
        
        pthread_create(&threads[userCount], NULL, userInteraction, (void*) &users[userCount]);
        userCount++;
        
        // Optional: introduce delay to simulate a gap between user logins
        sleep(1); 
    }
    
    for (int i = 0; i < userCount; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("All users have exited the reading session.\n");
    
    return 0;
}