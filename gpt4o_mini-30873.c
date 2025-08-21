//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

typedef struct {
    char *category;
    char *fortunes[MAX_FORTUNES];
} FortuneCategory;

void initialize_fortune_categories(FortuneCategory *categories) {
    // Initialize categories and fortunes
    categories[0].category = "Love";
    categories[0].fortunes[0] = "Love is just around the corner.";
    categories[0].fortunes[1] = "A new romance awaits you.";
    categories[0].fortunes[2] = "Your heart will soon find peace.";
    categories[0].fortunes[3] = "Someone is admiring you from afar.";
    categories[0].fortunes[4] = "Open your heart and let love in.";

    categories[1].category = "Career";
    categories[1].fortunes[0] = "An unexpected job offer will arrive.";
    categories[1].fortunes[1] = "You will soon receive recognition for your work.";
    categories[1].fortunes[2] = "A change in your career path is coming.";
    categories[1].fortunes[3] = "Networking will open new doors for you.";
    categories[1].fortunes[4] = "Your hard work will pay off soon.";

    categories[2].category = "Health";
    categories[2].fortunes[0] = "A positive change in your diet will improve your health.";
    categories[2].fortunes[1] = "Physical activity will bring you joy.";
    categories[2].fortunes[2] = "Meditation will provide clarity and peace.";
    categories[2].fortunes[3] = "Listen to your body; it knows what it needs.";
    categories[2].fortunes[4] = "Your health is on an upward trend.";

    categories[3].category = "Finance";
    categories[3].fortunes[0] = "A wise investment will soon yield great returns.";
    categories[3].fortunes[1] = "You will stumble upon a hidden source of income.";
    categories[3].fortunes[2] = "Saving will be beneficial in the near future.";
    categories[3].fortunes[3] = "A financial opportunity will come knocking.";
    categories[3].fortunes[4] = "Stay grounded; financial stability is within reach.";

    categories[4].category = "Travel";
    categories[4].fortunes[0] = "A journey to a distant land is in your future.";
    categories[4].fortunes[1] = "Adventure awaits; pack your bags!";
    categories[4].fortunes[2] = "Expect to meet interesting people while traveling.";
    categories[4].fortunes[3] = "Your wanderlust will soon lead you to new horizons.";
    categories[4].fortunes[4] = "Let the road guide you to new experiences.";
}

void display_fortune(FortuneCategory *categories, int category_index) {
    int fortune_index = rand() % 5;  // Randomly select a fortune
    printf("Your fortune in %s: %s\n", categories[category_index].category, categories[category_index].fortunes[fortune_index]);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    FortuneCategory categories[5];
    initialize_fortune_categories(categories);

    char input[100];
    int category_choice;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Ask a question about your future. Enter (1)Love, (2)Career, (3)Health, (4)Finance, (5)Travel or (0)Exit:\n");

    while (1) {
        printf("Your choice: ");
        fgets(input, sizeof(input), stdin);
        category_choice = atoi(input) - 1;  // Convert input to zero-based index

        if (category_choice < 0) {
            printf("Thank you for visiting the Fortune Teller. Goodbye!\n");
            break;  // Exit on choice 0
        } else if (category_choice >= 0 && category_choice < 5) {
            display_fortune(categories, category_choice);
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}