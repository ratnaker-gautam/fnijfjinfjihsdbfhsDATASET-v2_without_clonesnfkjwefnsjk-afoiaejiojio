//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the player structure
typedef struct player {
    char name[256];
    int score;
} player;

// Define the game state
typedef struct game_state {
    int num_players;
    player players[4];
} game_state;

// Define the XML parser
typedef struct xml_parser {
    char *xml;
    int len;
    int pos;
} xml_parser;

// Parse the XML document
void parse_xml(xml_parser *parser, game_state *state) {
    // Get the first player
    char *player_start = strstr(parser->xml, "<player>");
    if (!player_start) {
        return;
    }

    // Loop through the players
    while (player_start) {
        // Get the player's name
        char *name_start = strstr(player_start, "<name>");
        if (!name_start) {
            break;
        }
        char *name_end = strstr(name_start, "</name>");
        if (!name_end) {
            break;
        }
        strncpy(state->players[state->num_players].name, name_start + strlen("<name>"), name_end - name_start - strlen("</name>"));

        // Get the player's score
        char *score_start = strstr(player_start, "<score>");
        if (!score_start) {
            break;
        }
        char *score_end = strstr(score_start, "</score>");
        if (!score_end) {
            break;
        }
        state->players[state->num_players].score = atoi(score_start + strlen("<score>"));

        // Increment the number of players
        state->num_players++;

        // Get the next player
        player_start = strstr(player_start, "<player>");
    }
}

// Print the game state
void print_game_state(game_state *state) {
    for (int i = 0; i < state->num_players; i++) {
        printf("%s: %d\n", state->players[i].name, state->players[i].score);
    }
}

// Main function
int main() {
    // Create a game state
    game_state state;
    state.num_players = 0;

    // Create an XML parser
    xml_parser parser;
    parser.xml = "<players><player><name>John</name><score>10</score></player><player><name>Mary</name><score>20</score></player></players>";
    parser.len = strlen(parser.xml);
    parser.pos = 0;

    // Parse the XML document
    parse_xml(&parser, &state);

    // Print the game state
    print_game_state(&state);

    return 0;
}