#include <iostream>
#include <vector>
#include <limits>
using namespace std;

char HUMAN = 'X';
char AI = 'O';

// Print clean board (no numbers)
void printBoard(vector<char>& board) {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        cout << " " << board[i] << " ";
        if (i % 3 != 2) cout << "|";
        if (i % 3 == 2 && i != 8)
            cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

// Check win
bool checkWin(vector<char>& board, char player) {
    int winPatterns[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (auto& pattern : winPatterns) {
        if (board[pattern[0]] == player &&
            board[pattern[1]] == player &&
            board[pattern[2]] == player)
            return true;
    }
    return false;
}

// Check draw
bool isDraw(vector<char>& board) {
    for (char c : board)
        if (c == ' ')
            return false;
    return true;
}

// Minimax algorithm
int minimax(vector<char>& board, bool isMaximizing) {
    if (checkWin(board, AI)) return 1;
    if (checkWin(board, HUMAN)) return -1;
    if (isDraw(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = AI;
                bestScore = max(bestScore, minimax(board, false));
                board[i] = ' ';
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = HUMAN;
                bestScore = min(bestScore, minimax(board, true));
                board[i] = ' ';
            }
        }
        return bestScore;
    }
}

// Best move for AI
int getBestMove(vector<char>& board) {
    int bestScore = -1000;
    int move = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = AI;
            int score = minimax(board, false);
            board[i] = ' ';
            if (score > bestScore) {
                bestScore = score;
                move = i;
            }
        }
    }
    return move;
}

// Main game
int main() {
    vector<char> board(9, ' ');

    cout << "TIC TAC TOE (Human vs Computer)\n";
    cout << "You are X, Computer is O\n\n";

    cout << "Position mapping:\n";
    cout << "1 | 2 | 3\n";
    cout << "4 | 5 | 6\n";
    cout << "7 | 8 | 9\n\n";

    while (true) {
        printBoard(board);

        // Human move
        int move;
        cout << "Enter your move (1-9): ";
        cin >> move;
        move--;

        if (move < 0 || move > 8 || board[move] != ' ') {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        board[move] = HUMAN;

        if (checkWin(board, HUMAN)) {
            printBoard(board);
            cout << "You win!\n";
            break;
        }

        if (isDraw(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }

        // AI move
        int aiMove = getBestMove(board);
        board[aiMove] = AI;

        if (checkWin(board, AI)) {
            printBoard(board);
            cout << "Computer wins!\n";
            break;
        }

        if (isDraw(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }
    }

    return 0;
}
