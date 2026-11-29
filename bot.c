#include <limits.h>
#include <stddef.h>
#include "board.h"
#include "bot.h"

#define MAX_MOVES ((ROWS + 1) * COLS + ROWS * (COLS + 1))
#define SEARCH_DEPTH 3
#define BOT_PLAYER 'B'
#define HUMAN_PLAYER 'A'

typedef struct {
    int type; /* 0 = horizontal, 1 = vertical */
    int row;
    int col;
} Move;

typedef struct {
    int h[ROWS + 1][COLS];
    int v[ROWS][COLS + 1];
    int scoreA;
    int scoreB;
    char turn;
} SearchState;

static int boxComplete(const SearchState *state, int row, int col) {
    return state->h[row][col] && state->h[row + 1][col] &&
           state->v[row][col] && state->v[row][col + 1];
}

static int boxSideCount(const SearchState *state, int row, int col) {
    return state->h[row][col] + state->h[row + 1][col] +
           state->v[row][col] + state->v[row][col + 1];
}

static int countThreeSidedBoxes(const SearchState *state) {
    int count = 0;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (boxSideCount(state, row, col) == 3) {
                count++;
            }
        }
    }
    return count;
}

static void applyMove(SearchState *state, Move move, int *claimed) {
    *claimed = 0;

    if (move.type == 0) {
        state->h[move.row][move.col] = 1;
        if (move.row > 0 && boxComplete(state, move.row - 1, move.col)) {
            (*claimed)++;
        }
        if (move.row < ROWS && boxComplete(state, move.row, move.col)) {
            (*claimed)++;
        }
    } else {
        state->v[move.row][move.col] = 1;
        if (move.col > 0 && boxComplete(state, move.row, move.col - 1)) {
            (*claimed)++;
        }
        if (move.col < COLS && boxComplete(state, move.row, move.col)) {
            (*claimed)++;
        }
    }

    if (state->turn == BOT_PLAYER) {
        state->scoreB += *claimed;
    } else {
        state->scoreA += *claimed;
    }

    if (*claimed == 0) {
        state->turn = (state->turn == BOT_PLAYER) ? HUMAN_PLAYER : BOT_PLAYER;
    }
}

static int generateOrderedMoves(const SearchState *state, Move moves[MAX_MOVES]) {
    Move buckets[3][MAX_MOVES];
    int bucketCounts[3] = {0, 0, 0};
    int beforeThreats = countThreeSidedBoxes(state);

    for (int row = 0; row <= ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (!state->h[row][col]) {
                Move move = {0, row, col};
                SearchState next = *state;
                int claimed;
                applyMove(&next, move, &claimed);
                if (claimed > 0) {
                    buckets[0][bucketCounts[0]++] = move;
                } else if (countThreeSidedBoxes(&next) > beforeThreats) {
                    buckets[2][bucketCounts[2]++] = move;
                } else {
                    buckets[1][bucketCounts[1]++] = move;
                }
            }
        }
    }

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col <= COLS; col++) {
            if (!state->v[row][col]) {
                Move move = {1, row, col};
                SearchState next = *state;
                int claimed;
                applyMove(&next, move, &claimed);
                if (claimed > 0) {
                    buckets[0][bucketCounts[0]++] = move;
                } else if (countThreeSidedBoxes(&next) > beforeThreats) {
                    buckets[2][bucketCounts[2]++] = move;
                } else {
                    buckets[1][bucketCounts[1]++] = move;
                }
            }
        }
    }

    int total = 0;
    for (int bucket = 0; bucket < 3; bucket++) {
        for (int i = 0; i < bucketCounts[bucket]; i++) {
            moves[total++] = buckets[bucket][i];
        }
    }
    return total;
}

static int evaluateState(const SearchState *state) {
    int value = (state->scoreB - state->scoreA) * 100;
    int threats = countThreeSidedBoxes(state);

    /* A three-sided box is an immediate scoring opportunity for the player to move. */
    if (state->turn == BOT_PLAYER) {
        value += threats * 70;
    } else {
        value -= threats * 70;
    }
    return value;
}

static int minimax(const SearchState *state, int depth, int alpha, int beta) {
if (depth == 0) {
    return evaluateState(state);
}
Move moves[MAX_MOVES];
int moveCount = generateOrderedMoves(state, moves);

if (moveCount == 0) {
    return evaluateState(state);
}

    if (state->turn == BOT_PLAYER) {
        int best = INT_MIN;
        for (int i = 0; i < moveCount; i++) {
            SearchState next = *state;
            int claimed;
            applyMove(&next, moves[i], &claimed);
            int value = minimax(&next, depth - 1, alpha, beta);
            if (value > best) {
                best = value;
            }
            if (best > alpha) {
                alpha = best;
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }

    int best = INT_MAX;
    for (int i = 0; i < moveCount; i++) {
        SearchState next = *state;
        int claimed;
        applyMove(&next, moves[i], &claimed);
        int value = minimax(&next, depth - 1, alpha, beta);
        if (value < best) {
            best = value;
        }
        if (best < beta) {
            beta = best;
        }
        if (beta <= alpha) {
            break;
        }
    }
    return best;
}

int botChooseMove(int scoreA, int scoreB,
                  int *r1, int *c1, int *r2, int *c2) {
    if (r1 == NULL || c1 == NULL || r2 == NULL || c2 == NULL) {
        return 0;
    }

    SearchState current = {0};
    for (int row = 0; row <= ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            current.h[row][col] = horizontal[row][col];
        }
    }
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col <= COLS; col++) {
            current.v[row][col] = vertical[row][col];
        }
    }
    current.scoreA = scoreA;
    current.scoreB = scoreB;
    current.turn = BOT_PLAYER;

    Move moves[MAX_MOVES];
    int moveCount = generateOrderedMoves(&current, moves);
    if (moveCount == 0) {
        return 0;
    }

    int bestValue = INT_MIN;
    Move bestMove = moves[0];
    int alpha = INT_MIN;
    int beta = INT_MAX;

    for (int i = 0; i < moveCount; i++) {
        SearchState next = current;
        int claimed;
        applyMove(&next, moves[i], &claimed);
        int value = minimax(&next, SEARCH_DEPTH, alpha, beta);

        if (value > bestValue) {
            bestValue = value;
            bestMove = moves[i];
        }
        if (bestValue > alpha) {
            alpha = bestValue;
        }
    }

    if (bestMove.type == 0) {
        *r1 = bestMove.row;
        *c1 = bestMove.col;
        *r2 = bestMove.row;
        *c2 = bestMove.col + 1;
    } else {
        *r1 = bestMove.row;
        *c1 = bestMove.col;
        *r2 = bestMove.row + 1;
        *c2 = bestMove.col;
    }
    return 1;
}
