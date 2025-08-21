//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STORY_LENGTH 100

typedef struct {
    char prompt[50];
} Card;

void initializeDeck(Card deck[]) {
    char *prompts[] = {
        "Once upon a time, in a distant kingdom...",
        "Under the starry night sky, a secret was revealed...",
        "Amidst the blooming roses, two hearts intertwined...",
        "In a quaint little café, two strangers met...",
        "As the sun set, a promise was made...",
        "With each heart's whisper, love took flight...",
        "In a hidden garden, a magical moment occurred...",
        "Underneath the weeping willow, a letter was found...",
        "During the autumn festival, a dance ignited dreams...",
        "In the glow of the lanterns, love sparked and blossomed..."
    };

    for (int i = 0; i < 10; i++) {
        snprintf(deck[i].prompt, sizeof(deck[i].prompt), "%s", prompts[i]);
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < 10; i++) {
        int j = rand() % 10;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void drawCard(Card deck[], char *story, int *currentTurn) {
    if (*currentTurn < 10) {
        printf("Player %d, draw your card: %s\n", *currentTurn + 1, deck[*currentTurn].prompt);
        printf("Add to the story: ");
        char addition[MAX_STORY_LENGTH];
        fgets(addition, MAX_STORY_LENGTH, stdin);
        strcat(story, deck[*currentTurn].prompt);
        strcat(story, " ");
        strcat(story, addition);
        (*currentTurn)++;
    } else {
        printf("\nAll cards have been drawn!\n");
    }
}

void displayStory(const char *story) {
    printf("\n\nThe Tale of Enchanted Hearts:\n");
    printf("%s\n", story);
}

int main() {
    srand(time(NULL));
    Card deck[10];
    initializeDeck(deck);
    shuffleDeck(deck);

    char story[MAX_STORY_LENGTH * 10] = "";
    int currentTurn = 0;

    printf("Welcome to the Enchanted Romance Storytelling Game!\n");
    printf("Together, we will weave a romantic tale. Each player will take turns drawing a card and adding their touch to the story.\n");

    // Two players
    for (int player = 0; player < 2; player++) {
        while (currentTurn < 10) {
            drawCard(deck, story, &currentTurn);
            displayStory(story);
            printf("\n");
        }
    }

    printf("Thank you for playing! The story we created together is a magical representation of love and creativity.");
    return 0;
}