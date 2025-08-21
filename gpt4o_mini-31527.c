//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LEN 50

void printWelcomeMessage() {
    printf("======================================\n");
    printf("         Fortune Teller v1.0         \n");
    printf("======================================\n");
    printf("Welcome, dear traveler! I am here to unveil the mysteries of your future.\n");
    printf("Think carefully about your question as you seek your fortune...\n");
}

void getUserName(char *name) {
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;  // Remove newline character
}

void chooseFortune(char *fortune) {
    const char *fortunes[MAX_FORTUNES] = {
        "Great wealth and prosperity await you.",
        "Beware of those who wear masks; true intentions may be hidden.",
        "A moment of unexpected joy will brighten your day.",
        "Your greatest adventure is just around the corner.",
        "Trust your instincts; they will guide you to success.",
        "A new friend will come into your life when you least expect it.",
        "Be prepared for a challenging decision that may change your path.",
        "A secret admirer is watching you from afar.",
        "Your hard work will soon be rewarded in ways you cannot imagine.",
        "The stars favor you; your dreams will take flight."
    };

    srand(time(NULL));  // Seed the random number generator
    int randomIndex = rand() % MAX_FORTUNES;  // Generate a random index
    snprintf(fortune, 256, "%s", fortunes[randomIndex]);  // Copy fortune to the provided variable
}

void printFortune(const char *name, const char *fortune) {
    printf("\n======================================\n");
    printf("         Your Fortune, %s         \n", name);
    printf("--------------------------------------\n");
    printf("%s\n", fortune);
    printf("======================================\n");
}

int main() {
    char name[MAX_NAME_LEN];
    char fortune[256];

    printWelcomeMessage();
    getUserName(name);  // Getting the user's name
    chooseFortune(fortune);  // Choosing a random fortune
    printFortune(name, fortune);  // Displaying the fortune

    printf("Do you wish to ask another question? (yes/no): ");
    char response[4];
    fgets(response, sizeof(response), stdin);
    
    if (response[0] == 'y' || response[0] == 'Y') {
        // Loop until the user opts out
        while (response[0] == 'y' || response[0] == 'Y') {
            chooseFortune(fortune);
            printFortune(name, fortune);
            printf("Do you wish to ask another question? (yes/no): ");
            fgets(response, sizeof(response), stdin);
        }
    }

    printf("Thank you for visiting the Fortune Teller! Until next time...\n");
    return 0;
}