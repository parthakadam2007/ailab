
#include <stdio.h>
#include <stdlib.h>

#define ROWS 4
#define COLS 4
#define EMPTY ' '

char board[ROWS][COLS];

// Initialize board
void initialize()
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            board[i][j] = EMPTY;
        }
    }
}

// Display board
void display()
{
    printf("\n");

    for (int i = 0; i < ROWS; i++)
    {
        printf("|");

        for (int j = 0; j < COLS; j++)
        {
            printf(" %c |", board[i][j]);
        }

        printf("\n");
    }

    printf("-----------------\n");
    printf("  1   2   3   4\n\n");
}

// Drop piece into a column
int dropPiece(int col, char player)
{
    if (col < 0 || col >= COLS)
        return 0;

    for (int i = ROWS - 1; i >= 0; i--)
    {
        if (board[i][col] == EMPTY)
        {
            board[i][col] = player;
            return 1;
        }
    }

    return 0;
}

// Remove topmost piece from a column
void undoMove(int col)
{
    for (int i = 0; i < ROWS; i++)
    {
        if (board[i][col] != EMPTY)
        {
            board[i][col] = EMPTY;
            return;
        }
    }
}

// Check winning condition
int checkWin(char player)
{
    // Horizontal
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j <= COLS - 3; j++)
        {
            if (board[i][j] == player &&
                board[i][j+1] == player &&
                board[i][j+2] == player)
                return 1;
        }
    }

    // Vertical
    for (int i = 0; i <= ROWS - 3; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (board[i][j] == player &&
                board[i+1][j] == player &&
                board[i+2][j] == player)
                return 1;
        }
    }

    // Diagonal (top-left to bottom-right)
    for (int i = 0; i <= ROWS - 3; i++)
    {
        for (int j = 0; j <= COLS - 3; j++)
        {
            if (board[i][j] == player &&
                board[i+1][j+1] == player &&
                board[i+2][j+2] == player)
                return 1;
        }
    }

    // Diagonal (top-right to bottom-left)
    for (int i = 0; i <= ROWS - 3; i++)
    {
        for (int j = 2; j < COLS; j++)
        {
            if (board[i][j] == player &&
                board[i+1][j-1] == player &&
                board[i+2][j-2] == player)
                return 1;
        }
    }

    return 0;
}

// Check whether board is full
int isFull()
{
    for (int j = 0; j < COLS; j++)
    {
        if (board[0][j] == EMPTY)
            return 0;
    }

    return 1;
}

// Evaluation function
int evaluate()
{
    if (checkWin('X'))
        return 100;

    if (checkWin('O'))
        return -100;

    return 0;
}

// Minimax algorithm
int minimax(int depth, int isMax)
{
    int score = evaluate();

    if (score == 100 || score == -100)
        return score;

    if (isFull() || depth == 0)
        return 0;

    // MAX player
    if (isMax)
    {
        int best = -1000;

        for (int col = 0; col < COLS; col++)
        {
            if (dropPiece(col, 'X'))
            {
                int value = minimax(depth - 1, 0);

                undoMove(col);

                if (value > best)
                    best = value;
            }
        }

        return best;
    }

    // MIN player
    else
    {
        int best = 1000;

        for (int col = 0; col < COLS; col++)
        {
            if (dropPiece(col, 'O'))
            {
                int value = minimax(depth - 1, 1);

                undoMove(col);

                if (value < best)
                    best = value;
            }
        }

        return best;
    }
}

// Find best move for computer (MAX)
int findBestMove()
{
    int bestValue = -1000;
    int bestColumn = -1;

    for (int col = 0; col < COLS; col++)
    {
        if (dropPiece(col, 'X'))
        {
            int moveValue = minimax(4, 0);

            undoMove(col);

            if (moveValue > bestValue)
            {
                bestValue = moveValue;
                bestColumn = col;
            }
        }
    }

    return bestColumn;
}

// Main function
int main()
{
    int col;

    initialize();

    printf("===== CONNECT-3 GAME =====\n");
    printf("Player 1: X (Computer - MAX)\n");
    printf("Player 2: O (Human - MIN)\n");

    display();

    while (1)
    {
        // Computer's turn
        printf("\nComputer (X) is thinking...\n");

        col = findBestMove();

        if (col == -1)
        {
            printf("Game Draw!\n");
            break;
        }

        dropPiece(col, 'X');

        display();

        if (checkWin('X'))
        {
            printf("Computer (X) Wins!\n");
            break;
        }

        if (isFull())
        {
            printf("Game Draw!\n");
            break;
        }

        // Human's turn
        printf("Your turn (O). Enter column (1-4): ");
        scanf("%d", &col);

        col--;

        if (!dropPiece(col, 'O'))
        {
            printf("Invalid or Full Column! Try Again.\n");
            continue;
        }

        display();

        if (checkWin('O'))
        {
            printf("Human (O) Wins!\n");
            break;
        }

        if (isFull())
        {
            printf("Game Draw!\n");
            break;
        }
    }

    return 0;
}
