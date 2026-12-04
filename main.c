#include <stdio.h>
#include "game.h"
#include "network.h"

int main(void) {
    char line[32];
    int choice;

    printf("============================\n");
    printf("       DOTS AND BOXES\n");
    printf("============================\n");
    printf("1. Human vs Human\n");
    printf("2. Human vs Hard Bot\n");
    printf("3. Host network game\n4. Join network game\n");
    printf("Choose game mode: ");

    if (fgets(line, sizeof(line), stdin) == NULL || sscanf(line, "%d", &choice) != 1 ||
        (choice < 1 || choice > 4)) {
        printf("Invalid game mode. Please choose 1 to 4.\n");
        return 1;
    }

    if (choice >= 3) return networkGame(choice == 3);
    playGame(choice);
    return 0;
}
