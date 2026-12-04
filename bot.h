#ifndef BOT_H
#define BOT_H

/* Chooses a legal move for Player B. Returns 1 if a move was found, 0 otherwise. */
int botChooseMove(int scoreA, int scoreB,
                  int *r1, int *c1, int *r2, int *c2);

#endif
