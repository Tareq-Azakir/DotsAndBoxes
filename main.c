#include <stdio.h>
#include "game.h"

int main(void) {
    char line[32];
    int choice;

    printf("============================\n");
    printf("       DOTS AND BOXES\n");
    printf("============================\n");
    printf("1. Human vs Human\n");
    printf("2. Human vs Hard Bot\n");
    printf("Choose game mode: ");

    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, "%d", &choice) != 1 ||
        (choice != 1 && choice != 2)) {
        printf("Invalid game mode. Please choose 1 or 2.\n");
        return 1;
    }

    playGame(choice);
    return 0;
}
