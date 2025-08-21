//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int choice, option, haunted_house_num, ghost_num, sound_effect_num;

    // Create an array of haunted house numbers
    int haunted_house_nums[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Create an array of ghost numbers
    int ghost_nums[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Create an array of sound effect numbers
    int sound_effect_nums[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Get the user's choice of haunted house
    printf("Enter the number of the haunted house you want to visit: ");
    scanf("%d", &haunted_house_num);

    // Get the user's choice of ghost
    printf("Enter the number of the ghost you want to encounter: ");
    scanf("%d", &ghost_num);

    // Get the user's choice of sound effect
    printf("Enter the number of the sound effect you want to hear: ");
    scanf("%d", &sound_effect_num);

    // Play the sound effect
    play_sound_effect(sound_effect_nums[sound_effect_num - 1]);

    // Create the haunted house environment
    create_haunted_house(haunted_house_nums[haunted_house_num - 1]);

    // Encounter the ghost
    encounter_ghost(ghost_nums[ghost_num - 1]);

    // Exit the haunted house
    exit_haunted_house();

    return 0;
}

void play_sound_effect(int sound_effect_num)
{
    switch (sound_effect_num)
    {
        case 1:
            printf("SOUND EFFECT: Screaming\n");
            break;
        case 2:
            printf("SOUND EFFECT: Footsteps\n");
            break;
        case 3:
            printf("SOUND EFFECT: Creaking floorboards\n");
            break;
        case 4:
            printf("SOUND EFFECT: Ghostly moan\n");
            break;
        case 5:
            printf("SOUND EFFECT: Blood dripping\n");
            break;
        default:
            printf("Invalid sound effect number.\n");
            break;
    }
}

void create_haunted_house(int haunted_house_num)
{
    switch (haunted_house_num)
    {
        case 1:
            printf("You are in a dilapidated Victorian mansion.\n");
            break;
        case 2:
            printf("You are in a crumbling castle.\n");
            break;
        case 3:
            printf("You are in a haunted barn.\n");
            break;
        case 4:
            printf("You are in a creepy cottage.\n");
            break;
        case 5:
            printf("You are in a mysterious temple.\n");
            break;
        default:
            printf("Invalid haunted house number.\n");
            break;
    }
}

void encounter_ghost(int ghost_num)
{
    switch (ghost_num)
    {
        case 1:
            printf("You encounter a ghostly figure with a long, flowing black dress and a pale, sickly-yellow complexion.\n");
            break;
        case 2:
            printf("You encounter a ghostly figure in a white dress and a shroud. Its eyes glow red.\n");
            break;
        case 3:
            printf("You encounter a ghostly figure in a bloodstained trench coat and a butcher's knife. Its eyes burn with hatred.\n");
            break;
        case 4:
            printf("You encounter a ghostly figure in a torn dress and a broken hand. Its eyes are full of despair.\n");
            break;
        case 5:
            printf("You encounter a ghostly figure in a hooded sweatshirt and a mask. Its eyes are cold and calculating.\n");
            break;
        default:
            printf("Invalid ghost number.\n");
            break;
    }
}

void exit_haunted_house()
{
    printf("You have successfully exited the haunted house.\n");
}