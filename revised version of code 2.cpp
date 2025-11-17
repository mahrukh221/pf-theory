#include <stdio.h>
#include <stdlib.h>
#include <math.h> 

#define N 4

int board[N][N];

void printBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", board[i][j] ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("-------------------\n");
}

void printDirection(int r0, int c0, int r, int c) {
    if (r0 == r) {
        if (c0 < c) printf("from left (%d,%d)\n", r0, c0);
        else printf("from right (%d,%d)\n", r0, c0);
        return;
    }

    if (c0 == c) {
        if (r0 < r) printf("from above (%d,%d)\n", r0, c0);
        else printf("from below (%d,%d)\n", r0, c0);
        return;
    }

    if (abs(r0 - r) == abs(c0 - c)) {
        if ((r0 < r) && (c0 < c)) printf("from upper-left (%d,%d)\n", r0, c0);
        else if ((r0 < r) && (c0 > c)) printf("from upper-right (%d,%d)\n", r0, c0);
        else if ((r0 > r) && (c0 < c)) printf("from lower-left (%d,%d)\n", r0, c0);
        else if ((r0 > r) && (c0 > c)) printf("from lower-right (%d,%d)\n", r0, c0);
    }
}

int isSafeWithReason(int r, int c) {
    for (int r0 = 0; r0 < r; r0++) {
        for (int c0 = 0; c0 < N; c0++) {
            if (board[r0][c0] == 0) continue;

            if (c0 == c) {
                printf("Reject (%d,%d): same column ", r, c);
                printDirection(r0, c0, r, c);
                return 0;
            }

            if (abs(r0 - r) == abs(c0 - c)) {
                printf("Reject (%d,%d): diagonal ", r, c);
                printDirection(r0, c0, r, c);
                return 0;
            }
        }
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

        if (isSafeWithReason(row, col)) {
            board[row][col] = 1;

            printf("Placed Q at (%d,%d)\n", row, col);
            printBoard();

            if (solve(row + 1)) {
                solutions_found++;
            }
            
            board[row][col] = 0;
            
            printf("Backtrack: removed Q from (%d,%d)\n", row, col);
            printBoard();
        }
    }
    
    return solutions_found > 0 ? 1 : 0;
}

int main() {
    printf("=== 4 QUEEN BACKTRACKING TRACE ===\n\n");
    
    int total_solutions = solve(0);

    printf("\nTotal solutions found: %d\n", total_solutions);
    
    return 0;
}
