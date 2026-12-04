#include <stdio.h>
#include <string.h>
#include "board.h"
#include "bot.h"
#include "game.h"
#include "network.h"

static char boxes[ROWS][COLS] = {{0}};

static int claimBoxes(int player) {
    int claimed = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (boxes[row][col] != 0) {
                continue;
            }

            if (horizontal[row][col] && horizontal[row + 1][col] &&
                vertical[row][col] && vertical[row][col + 1]) {
                boxes[row][col] = (char)player;
                setBoxOwner(row, col, (char)player);
                claimed++;
            }
        }
    }
    return claimed;
}

static int readHumanMove(int *r1, int *c1, int *r2, int *c2) {
    char line[128];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    if (sscanf(line, " %d %d %d %d %c", r1, c1, r2, c2, &extra) != 4) {
        return -1;
    }
    return 1;
}

void playGame(int mode) {
    int scoreA = 0;
    int scoreB = 0;
    int player = 'A';
    int r1, c1, r2, c2;

    displayBoard();
    while (scoreA + scoreB < ROWS * COLS) {
        
        int remote = (mode == 3 && player == 'B') || (mode == 4 && player == 'A');
        if (remote) {
            printf("Waiting for Player %c...\n", player); fflush(stdout);
            if (!networkReceive(&r1,&c1,&r2,&c2)) { puts("Peer disconnected."); return; }
        } else if (mode == 2 && player == 'B') {
            printf("\nHard Bot is thinking...\n");
            if (!botChooseMove(scoreA, scoreB, &r1, &c1, &r2, &c2)) {
                printf("The bot could not find a legal move.\n");
                break;
            }
            printf("Hard Bot draws: (%d,%d) to (%d,%d)\n", r1, c1, r2, c2);
        } else {
            printf("\nPlayer %c's turn\n", player);
            printf("Enter row1 col1 row2 col2: ");
            int inputStatus = readHumanMove(&r1, &c1, &r2, &c2);
            if (inputStatus == 0) {
                printf("Input ended. Game stopped.\n");
                return;
            }
            if (inputStatus < 0) {
                printf("Invalid input. Enter exactly four integers.\n");
                continue;
            }
        }

        if (!drawLine(r1, c1, r2, c2)) {
            printf("Invalid move! Choose an unused line between adjacent dots.\n");
            if (remote) { puts("Invalid remote move. Game stopped."); return; }
            if (mode == 2 && player == 'B') {
                printf("Bot selected an invalid move; stopping to avoid an endless loop.\n");
                return;
            }
            continue;
        }

        if (mode >= 3 && !remote && !networkSend(r1,c1,r2,c2)) { puts("Connection lost."); return; }
        int claimed = claimBoxes(player);
        if (player == 'A') {
            scoreA += claimed;
        } else {
            scoreB += claimed;
        }

        displayBoard();
        printf("\nPlayer A: %d | Player B: %d\n", scoreA, scoreB);

        if (claimed > 0) {
            printf("Player %c completed %d box(es) and gets another turn!\n", player, claimed);
        } else {
            player = (player == 'A') ? 'B' : 'A';
        }
    }

    displayBoard();
    printf("\nFINAL SCORE\n");
    printf("Player A: %d\n", scoreA);
    printf("Player B: %d\n", scoreB);

    if (scoreA > scoreB) {
        printf("Player A wins!\n");
    } else if (scoreB > scoreA) {
        printf("%s wins!\n", mode == 2 ? "Hard Bot" : "Player B");
    } else {
        printf("It's a tie!\n");
    }
}
