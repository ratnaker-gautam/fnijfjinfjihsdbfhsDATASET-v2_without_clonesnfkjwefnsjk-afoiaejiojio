//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: surprised
// Surprised C Image Editor

// Function to display a surprise message
void surprise(void)
{
    printf("😱 OH MY GOSH, YOU'VE OPENED THE SURPRISED C Image Editor!\n");
    printf("🤯 THIS IS NOT YOUR AVERAGE IMAGE EDITOR, IT'S A SURPRISE-FILLED ADVENTURE!\n");
    printf("🎉 YOU CAN CHOOSE TO EDIT IMAGES, OR PLAY GAMES, OR EVEN GO ON A SURPRISE-FILLED JOURNEY!\n");
    printf("🤔 BUT WAIT, THERE'S MORE! YOU CAN ALSO ENCOUNTER SURPRISING Easter Eggs AND SECRETS!\n");
    printf("😅 SO, ARE YOU READY TO START YOUR SURPRISED C Image Editor ADVENTURE? (Y/N) ");
}

// Function to display a surprise Easter egg
void easterEgg(void)
{
    printf("🥚 OH MY GOSH, YOU'VE FOUND A SURPRISING EASTER EGG!\n");
    printf("🐰 YOU'VE UNLOCKED A SECRET FEATURE IN THE SURPRISED C Image Editor!\n");
    printf("🎉 THIS EASTER EGG WILL GIVE YOU A SPECIAL POWER, LIKE THE ABILITY TO FLY OR TO BE INVISIBLE!\n");
    printf("🤔 BUT WAIT, THERE'S MORE! YOU CAN ALSO FIND MORE EASTER EGGS AND SECRETS IN THE SURPRISED C Image Editor!\n");
}

// Function to edit an image
void editImage(void)
{
    // Image editing code here
}

// Function to play a game
void playGame(void)
{
    // Game code here
}

int main(void)
{
    // Start the surprised C Image Editor
    surprise();

    // Ask the user to choose an option
    printf("🤔 WHAT WOULD YOU LIKE TO DO TODAY? (1) EDIT AN IMAGE, (2) PLAY A GAME, OR (3) GO ON A SURPRISE-FILLED JOURNEY? ");

    // Get the user's input
    int choice = getchar();

    // Based on the user's input, call the appropriate function
    switch (choice) {
        case '1':
            editImage();
            break;
        case '2':
            playGame();
            break;
        case '3':
            surprise(); // Call the surprise function to start a new surprise-filled journey
            break;
        default:
            printf("😳 OOPS, YOU ENTERED AN INVALID CHOICE. TRY AGAIN!");
            break;
    }

    return 0;
}