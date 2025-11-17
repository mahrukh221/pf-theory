#include <stdio.h>
#include <stdlib.h>

#define N 4

int board[N][N];
int col_used[N];
int diag_left_used[2 * N - 1]; 
int diag_right_used[2 * N - 1]; 

#define MAIN_DIAG_INDEX(row, col) ((row) - (col) + N - 1)
#define ANTI_DIAG_INDEX(row, col) ((row) + (col))

void printBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", board[i][j] ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("-------------------\n");
}

int isSafe(int row, int col) {
    if (col_used[col]) {
        printf("Reject (%d,%d): conflict in column\n", row, col);
        return 0;
    }

    if (diag_left_used[MAIN_DIAG_INDEX(row, col)]) {
        printf("Reject (%d,%d): conflict in main diagonal\n", row, col);
        return 0;
    }

    if (diag_right_used[ANTI_DIAG_INDEX(row, col)]) {
        printf("Reject (%d,%d): conflict in anti-diagonal\n", row, col);
        return 0;
    }

    return 1;
}

int solve(int row) {
    if (row == N) {
        printf("\n/***** Solution found: *****/\n");
        printBoard();
        return 1;
    }

    int solutions_found = 0;
    
    for (int col = 0; col < N; col++) {
        printf("Trying (%d,%d)...\n", row, col);

        if (isSafe(row, col)) {
            board[row][col] = 1;
            col_used[col] = 1;
            diag_left_used[MAIN_DIAG_INDEX(row, col)] = 1;
            diag_right_used[ANTI_DIAG_INDEX(row, col)] = 1;

            printf("Placed Q at (%d,%d)\n", row, col);
            printBoard();

            solutions_found += solve(row + 1);
            
            board[row][col] = 0;
            col_used[col] = 0;
            diag_left_used[MAIN_DIAG_INDEX(row, col)] = 0;
            diag_right_used[ANTI_DIAG_INDEX(row, col)] = 0;
            
            printf("Backtrack: removed Q from (%d,%d)\n", row, col);
            printBoard();
        }
    }
    
    return solutions_found;
}

int main() {
    printf("=== 4 QUEEN BACKTRACKING TRACE ===\n\n");
    
    int total_solutions = solve(0);

    printf("\nTotal solutions found: %d\n", total_solutions);
    
    return 0;
}
