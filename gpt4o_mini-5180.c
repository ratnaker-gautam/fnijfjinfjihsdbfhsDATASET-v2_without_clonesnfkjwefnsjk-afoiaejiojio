//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LENGTH 50

// Function declarations
void print_welcome_message();
void get_user_name(char *name);
int get_random_index(int max);
void print_fortune(const char *fortune);

int main() {
    char user_name[MAX_NAME_LENGTH];
    const char *fortunes[MAX_FORTUNES] = {
        "You will soon embark on a new adventure.",
        "Your hard work will soon pay off.",
        "Happiness is just around the corner.",
        "An old friend will soon re-enter your life.",
        "A surprise will bring you joy.",
        "Financial stability is on its way.",
        "You will meet someone special.",
        "Patience is the key to success.",
        "A change of scenery will benefit you.",
        "Your talents will be recognized."
    };

    // Seed the random generator
    srand(time(NULL));

    print_welcome_message();
    get_user_name(user_name);
    
    int index = get_random_index(MAX_FORTUNES);
    print_fortune(fortunes[index]);
    
    return 0;
}

void print_welcome_message() {
    printf("*********************************\n");
    printf("* Welcome to the Fortune Teller! *\n");
    printf("*********************************\n");
    printf("Let us discover what the future holds for you.\n\n");
}

void get_user_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
}

int get_random_index(int max) {
    return rand() % max;
}

void print_fortune(const char *fortune) {
    printf("\nHello! Your fortune for today is:\n");
    printf("\"%s\"\n", fortune);
    printf("Thank you for visiting the Fortune Teller. Have a great day, and good luck!\n");
}