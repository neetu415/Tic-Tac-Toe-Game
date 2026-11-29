#include <stdio.h>

#define SIZE 3

void initBoard(char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = ' ';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int r = 0; r < SIZE; r++) {
        printf(" %c | %c | %c \n", board[r][0], board[r][1], board[r][2]);
        if (r < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int isValidMove(char board[SIZE][SIZE], int row, int col) {
    if (row < 1 || row > SIZE || col < 1 || col > SIZE) {
        return 0;
    }
    return board[row - 1][col - 1] == ' ';
}

int checkWin(char board[SIZE][SIZE], char mark) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) {
            return 1;
        }
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) {
            return 1;
        }
    }
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) {
        return 1;
    }
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) {
        return 1;
    }
    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    char board[SIZE][SIZE];
    int scoreX = 0, scoreO = 0, draws = 0;
    char playAgain = 'y';

    printf("=== Two-Player Tic-Tac-Toe ===\n");
    printf("Player 1 = X | Player 2 = O\n");
    printf("Enter row and column numbers from 1 to 3.\n");

    while (playAgain == 'y' || playAgain == 'Y') {
        char currentPlayer = 'X';
        int gameOver = 0;

        initBoard(board);

        while (!gameOver) {
            int row, col;
            printBoard(board);
            printf("Player %c's turn. Enter row and column (1-3): ", currentPlayer);

            if (scanf("%d %d", &row, &col) != 2) {
                printf("Invalid input! Please enter two numbers.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();

            if (!isValidMove(board, row, col)) {
                printf("Invalid move! Choose an empty cell between 1 and 3.\n");
                continue;
            }

            board[row - 1][col - 1] = currentPlayer;

            if (checkWin(board, currentPlayer)) {
                printBoard(board);
                printf("Player %c wins the round!\n", currentPlayer);
                if (currentPlayer == 'X') {
                    scoreX++;
                } else {
                    scoreO++;
                }
                gameOver = 1;
            } else if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                draws++;
                gameOver = 1;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        printf("\n--- Scoreboard ---\n");
        printf("Player X: %d | Player O: %d | Draws: %d\n", scoreX, scoreO, draws);
        printf("Play another round? (y/n): ");
        if (scanf(" %c", &playAgain) != 1) {
            break;
        }
        clearInputBuffer();
    }

    printf("\nFinal Score -> Player X: %d | Player O: %d | Draws: %d\n", scoreX, scoreO, draws);
    printf("Thanks for playing!\n");
    return 0;
}
