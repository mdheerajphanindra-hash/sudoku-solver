#include <iostream>
using namespace std;

// Function to print the sudoku grid nicely
void printBoard(int board[9][9]) {
    cout << "\n-------------------------\n";
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (j % 3 == 0) {
                cout << "| ";
            }
            cout << board[i][j] << " ";
        }
        cout << "|\n";
        if ((i + 1) % 3 == 0) {
            cout << "-------------------------\n";
        }
    }
}

// Function to check if we can place a number in that position
bool isSafe(int board[9][9], int row, int col, int num) {
    // Checking the row
    for (int j = 0; j < 9; j++) {
        if (board[row][j] == num) {
            return false;
        }
    }

    // Checking the column
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }

    // Checking the 3x3 small box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }

    // If it passes all checks, it is safe
    return true;
}

// Recursive function to solve the puzzle using backtracking
bool solveSudoku(int board[9][9]) {
    int row = -1;
    int col = -1;
    bool foundEmpty = false;

    // Looking for an empty spot containing 0
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                row = i;
                col = j;
                foundEmpty = true;
                break;
            }
        }
        if (foundEmpty == true) {
            break;
        }
    }

    // If no empty cell is found, the sudoku is completely solved
    if (foundEmpty == false) {
        return true;
    }

    // Trying numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // place the number

            // recursively try to solve rest of the board
            if (solveSudoku(board) == true) {
                return true;
            }

            // Undo the step if it doesn't lead to a solution (Backtrack)
            board[row][col] = 0;
        }
    }
    
    return false; // triggers backtracking
}

int main() {
    int board[9][9];

    cout << "Enter the 9x9 Sudoku Puzzle (Enter 0 for empty spaces):" << endl;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cin >> board[i][j];
        }
    }

    cout << "\nSolving the puzzle..." << endl;
    
    if (solveSudoku(board) == true) {
        cout << "\nSudoku Solved Successfully:" << endl;
        printBoard(board);
    } else {
        cout << "\nNo solution exists for this puzzle." << endl;
    }

    return 0;
}