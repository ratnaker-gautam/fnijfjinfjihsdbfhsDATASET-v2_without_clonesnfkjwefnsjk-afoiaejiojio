//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define MAX_OPTIONS 5
#define MAX_CMD_LEN 50

typedef struct {
    char name[50];
    char description[100];
    char* options[MAX_OPTIONS];
    int num_options;
} Room;

Room rooms[5];

void setup() {
    strcpy(rooms[0].name, "Forest");
    strcpy(rooms[0].description, "You are in the peaceful forest. The sun is shining and birds are singing.");
    rooms[0].num_options = 2;
    rooms[0].options[0] = "Explore forest";
    rooms[0].options[1] = "Go to the lake";

    strcpy(rooms[1].name, "Lake");
    strcpy(rooms[1].description, "You are by the calm lake. The water reflects the clear blue sky.");
    rooms[1].num_options = 2;
    rooms[1].options[0] = "Swim in the lake";
    rooms[1].options[1] = "Go back to the forest";

    strcpy(rooms[2].name, "Meadow");
    strcpy(rooms[2].description, "You are in the beautiful meadow. The sunflowers are in full bloom.");
    rooms[2].num_options = 1;
    rooms[2].options[0] = "Explore meadow";

    strcpy(rooms[3].name, "House");
    strcpy(rooms[3].description, "You are in your cozy house. The fireplace is crackling and the smell of fresh bread fills the room.");
    rooms[3].num_options = 1;
    rooms[3].options[0] = "Relax in the house";

    strcpy(rooms[4].name, "End");
    strcpy(rooms[4].description, "Congratulations, you have completed the peaceful adventure!");
    rooms[4].num_options = 0;
}

int main() {
    char cmd[MAX_CMD_LEN];
    int current_room = 0;

    setup();

    while (1) {
        printf("\n%s\n", rooms[current_room].description);
        printf("What would you like to do?\n");
        for (int i = 0; i < rooms[current_room].num_options; i++) {
            printf("%d. %s\n", i+1, rooms[current_room].options[i]);
        }
        scanf("%s", cmd);

        for (int i = 0; i < rooms[current_room].num_options; i++) {
            if (strcmp(cmd, rooms[current_room].options[i]) == 0) {
                current_room = i;
                break;
            }
        }

        if (current_room == 4) {
            printf("\nGame Over!\n");
            break;
        }
    }

    return 0;
}