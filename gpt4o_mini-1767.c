//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PLAYERS 5
#define CARD_SIZE 5
#define BINGO_NUM_COUNT 75

int bingoNumbers[BINGO_NUM_COUNT];
bool playersCards[MAX_PLAYERS][CARD_SIZE][CARD_SIZE];
int numbersCalled[BINGO_NUM_COUNT]; // Track called numbers for bingo checking
int numberOfPlayers = 0;

void initializeBingoNumbers() {
    for (int i = 0; i < BINGO_NUM_COUNT; i++) {
        bingoNumbers[i] = i + 1;
        numbersCalled[i] = 0;
    }
    srand(time(NULL));
    for (int i = 0; i < BINGO_NUM_COUNT; i++) {
        int j = rand() % BINGO_NUM_COUNT;
        int temp = bingoNumbers[i];
        bingoNumbers[i] = bingoNumbers[j];
        bingoNumbers[j] = temp;
    }
}

void printCard(int playerIndex) {
    printf("Player %d's Bingo Card:\n", playerIndex + 1);
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (playersCards[playerIndex][i][j])
                printf(" X ");
            else
                printf("%2d ", (i * CARD_SIZE + j) + 1);
        }
        printf("\n");
    }
    printf("\n");
}

bool checkBingo(int playerIndex) {
    // Check rows and columns
    for (int i = 0; i < CARD_SIZE; i++) {
        if ((playersCards[playerIndex][i][0] && playersCards[playerIndex][i][1] &&
             playersCards[playerIndex][i][2] && playersCards[playerIndex][i][3] &&
             playersCards[playerIndex][i][4]) ||
            (playersCards[playerIndex][0][i] && playersCards[playerIndex][1][i] &&
             playersCards[playerIndex][2][i] && playersCards[playerIndex][3][i] &&
             playersCards[playerIndex][4][i])) {
            return true;
        }
    }
    // Check diagonals
    if ((playersCards[playerIndex][0][0] && playersCards[playerIndex][1][1] &&
         playersCards[playerIndex][2][2] && playersCards[playerIndex][3][3] &&
         playersCards[playerIndex][4][4]) ||
        (playersCards[playerIndex][0][4] && playersCards[playerIndex][1][3] &&
         playersCards[playerIndex][2][2] && playersCards[playerIndex][3][1] &&
         playersCards[playerIndex][4][0])) {
        return true;
    }
    return false;
}

void drawNumber(int *clientSocket) {
    static int currentDrawIndex = 0;
    
    if (currentDrawIndex < BINGO_NUM_COUNT) {
        int drawnNumber = bingoNumbers[currentDrawIndex++];
        printf("Drawn Number: %d\n", drawnNumber);
        
        // Announce the number to all players
        for (int i = 0; i < numberOfPlayers; i++) {
            if (send(clientSocket[i], &drawnNumber, sizeof(drawnNumber), 0) < 0) {
                perror("Send failed");
            }
        }
    }
}

void initializeBingoCard(int playerIndex) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            playersCards[playerIndex][i][j] = false;
        }
    }
    
    int tempCard[CARD_SIZE * CARD_SIZE];
    for (int i = 0; i < CARD_SIZE * CARD_SIZE; i++) {
        tempCard[i] = i + 1;
    }
    
    for (int i = 0; i < CARD_SIZE * CARD_SIZE; i++) {
        int j = rand() % (CARD_SIZE * CARD_SIZE);
        int temp = tempCard[i];
        tempCard[i] = tempCard[j];
        tempCard[j] = temp;
    }
    
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            playersCards[playerIndex][i][j] = tempCard[i * CARD_SIZE + j];
        }
    }
}

int main() {
    int serverSocket, clientSocket[MAX_PLAYERS];
    struct sockaddr_in address;
    socklen_t addrLen = sizeof(address);
    
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(serverSocket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(serverSocket, MAX_PLAYERS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    initializeBingoNumbers();
    
    printf("Waiting for players to join...\n");
    
    while (numberOfPlayers < MAX_PLAYERS) {
        clientSocket[numberOfPlayers] = accept(serverSocket, (struct sockaddr *)&address, &addrLen);
        if (clientSocket[numberOfPlayers] < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("Player %d joined!\n", numberOfPlayers + 1);
        initializeBingoCard(numberOfPlayers);
        printCard(numberOfPlayers);
        numberOfPlayers++;
        
        if (numberOfPlayers == MAX_PLAYERS) {
            printf("Starting the Bingo game!\n");
            for (int i = 0; i < BINGO_NUM_COUNT; i++) {
                drawNumber(clientSocket);
                sleep(1);
            }
            break;
        }
    }
    
    for (int i = 0; i < numberOfPlayers; i++) {
        close(clientSocket[i]);
    }
    
    close(serverSocket);
    return 0;
}