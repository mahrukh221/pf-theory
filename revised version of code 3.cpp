#include <stdio.h>
#include <stdlib.h>

#define N 4

int board[N][N];
int cols[N]; 
int diag1[2*N-1];
int diag2[2*N-1]; 
int queen_row_of_col[N];

void printBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", board[i][j] ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("-------------------\n");
}

void init() {
    for (int i=0; i<N; i++) {
        cols[i]=0;
        queen_row_of_col[i]=-1;
    }
    for (int i=0; i<2*N-1; i++) {
        diag1[i]=0;
        diag2[i]=0;
    }
}

void find_and_print_attacker_on_col(int r, int c) {
    int r0 = queen_row_of_col[c];
    printf("Reject (%d,%d): conflict in column with queen at (%d,%d) -> from %s\n", 
           r, c, r0, c, (r0 < r) ? "above" : "below");
}

void find_and_print_attacker_on_diag1(int r, int c) {
    int r0, c0;
    for (r0 = 0; r0 < r; r0++) {
        c0 = r0 - r + c;
        if (c0 >= 0 && c0 < N && board[r0][c0] == 1) {
            printf("Reject (%d,%d): diagonal (r+c) conflict with (%d,%d) -> ", r, c, r0, c0);
            if (r0 < r && c0 < c) printf("upper-left\n");
            else if (r0 < r && c0 > c) printf("upper-right\n");
            else if (r0 > r && c0 < c) printf("lower-left\n");
            else if (r0 > r && c0 > c) printf("lower-right\n");
            return;
        }
    }
}

void find_and_print_attacker_on_diag2(int r, int c) {
    int r0, c0;
    for (r0 = 0; r0 < r; r0++) {
        c0 = r + c - r0;
        if (c0 >= 0 && c0 < N && board[r0][c0] == 1) {
            printf("Reject (%d,%d): diagonal (r-c) conflict with (%d,%d) -> ", r, c, r0, c0);
            if (r0 < r && c0 < c) printf("upper-left\n");
            else if (r0 < r && c0 > c) printf("upper-right\n");
            else if (r0 > r && c0 < c) printf("lower-left\n");
            else if (r0 > r && c0 > c) printf("lower-right\n");
            return;
        }
    }
}

int isSafeBookkeeping(int r, int c) {
    if (cols[c]) {
        find_and_print_attacker_on_col(r, c);
        return 0;
    }
    if (diag1[r+c]) {
        find_and_print_attacker_on_diag1(r, c);
        return 0;
    }
    if (diag2[r - c + (N - 1)]) {
        find_and_print_attacker_on_diag2(r, c);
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

        if (isSafeBookkeeping(row, col)) {
            // Place Queen and update bookkeeping
            board[row][col] = 1;
            cols[col] = 1;
            diag1[row + col] = 1;
            diag2[row - col + (N - 1)] = 1;
            queen_row_of_col[col] = row;

            printf("Placed Q at (%d,%d)\n", row, col);
            printBoard();

            solutions_found += solve(row + 1);
            
            // Backtrack
            board[row][col] = 0;
            cols[col] = 0;
            diag1[row + col] = 0;
            diag2[row - col + (N - 1)] = 0;
            queen_row_of_col[col] = -1;
            
            printf("Backtrack: removed Q from (%d,%d)\n", row, col);
            printBoard();
        }
    }
    
    return solutions_found;
}

int main() {
    init();

    printf("=== 4 QUEEN BACKTRACKING TRACE ===\n\n");
    
    int total_solutions = solve(0);

    printf("\nTotal solutions found: %d\n", total_solutions);
    
    return 0;
}
