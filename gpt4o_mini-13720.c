//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: romantic
#include <stdio.h>
#include <string.h>

#define MAX_LOVE_QUOTES 10
#define MAX_LENGTH 256

// A poetic struct to hold our love quotes
typedef struct {
    char author[MAX_LENGTH];
    char quote[MAX_LENGTH];
} LoveQuote;

// Function to display a love quote
void displayQuote(LoveQuote quote) {
    printf("\"%s\" - %s\n\n", quote.quote, quote.author);
}

// Function to create a collection of romantic quotes
void createLoveQuotes(LoveQuote *quotes) {
    strcpy(quotes[0].author, "Pablo Neruda");
    strcpy(quotes[0].quote, "I love you without knowing how, or when, or from where, I love you directly without problems or pride.");

    strcpy(quotes[1].author, "Rumi");
    strcpy(quotes[1].quote, "Love is the bridge between you and everything.");

    strcpy(quotes[2].author, "Jane Austen");
    strcpy(quotes[2].quote, "You have bewitched me, body and soul, and I love, I love, I love you.");

    strcpy(quotes[3].author, "Victor Hugo");
    strcpy(quotes[3].quote, "Life is the flower for which love is the honey.");

    strcpy(quotes[4].author, "Maya Angelou");
    strcpy(quotes[4].quote, "I've learned that people will forget what you said, people will forget what you did, but people will never forget how you made them feel.");

    strcpy(quotes[5].author, "Albert Einstein");
    strcpy(quotes[5].quote, "Gravitation is not responsible for people falling in love.");

    strcpy(quotes[6].author, "Khalil Gibran");
    strcpy(quotes[6].quote, "Love is the only freedom in the world because it so elevates the spirit that the laws of humanity and the phenomena of nature do not alter its course.");

    strcpy(quotes[7].author, "Oscar Wilde");
    strcpy(quotes[7].quote, "The heart was made to be broken.");

    strcpy(quotes[8].author, "Eleanor Roosevelt");
    strcpy(quotes[8].quote, "The future belongs to those who believe in the beauty of their dreams.");

    strcpy(quotes[9].author, "Friedrich Nietzsche");
    strcpy(quotes[9].quote, "It is not a lack of love, but a lack of friendship that makes unhappy marriages.");
}

// Function to stir the heart
void stirTheHeart(LoveQuote *quotes, int count) {
    printf("*** A Romantic Evening Inspiration ***\n\n");
    for (int i = 0; i < count; i++) {
        displayQuote(quotes[i]);
    }
    printf("May these words inspire your love today and always.\n");
}

// Main function to bring the program to life
int main() {
    LoveQuote quotes[MAX_LOVE_QUOTES];
    createLoveQuotes(quotes);

    // Echo the beauty of love
    stirTheHeart(quotes, MAX_LOVE_QUOTES);

    // Ask the user for their own romantic quote
    char userQuote[MAX_LENGTH];
    char userAuthor[MAX_LENGTH];

    printf("Would you like to share your own romantic quote? (yes/no): ");
    char response[4];
    scanf("%3s", response);

    if (strcmp(response, "yes") == 0) {
        printf("Please enter your quote: ");
        getchar(); // Clear the newline from previous input
        fgets(userQuote, sizeof(userQuote), stdin);
        
        // Remove newline character from input
        userQuote[strcspn(userQuote, "\n")] = 0;

        printf("Who is the author of this quote? ");
        fgets(userAuthor, sizeof(userAuthor), stdin);
        
        // Remove newline character from input
        userAuthor[strcspn(userAuthor, "\n")] = 0;

        printf("\nYour beautiful quote is added:\n");
        
        LoveQuote userLoveQuote;
        strcpy(userLoveQuote.quote, userQuote);
        strcpy(userLoveQuote.author, userAuthor);
        
        displayQuote(userLoveQuote);
    } else {
        printf("Thank you for sharing this romantic evening with us!\n");
    }

    printf("May love blossom in every heart!\n");
    return 0;
}