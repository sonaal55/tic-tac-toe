#include <iostream>

using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char currentMarker;
int currentPlayer;

void drawBoard() {

    cout << "\n";

    for(int i = 0; i < 3; i++) {

        for(int j = 0; j < 3; j++) {

            cout << " " << board[i][j];

            if(j < 2)
                cout << " |";
        }

        cout << endl;

        if(i < 2)
            cout << "---|---|---" << endl;
    }

    cout << "\n";
}

bool placeMarker(int slot) {

    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if(board[row][col] != 'X' && board[row][col] != 'O') {

        board[row][col] = currentMarker;
        return true;
    }

    return false;
}

int winner() {

    // Rows
    for(int i = 0; i < 3; i++) {

        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return currentPlayer;
    }

    // Columns
    for(int i = 0; i < 3; i++) {

        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return currentPlayer;
    }

    // Diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return currentPlayer;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return currentPlayer;

    return 0;
}

void switchPlayer() {

    if(currentMarker == 'X') {

        currentMarker = 'O';
        currentPlayer = 2;
    }
    else {

        currentMarker = 'X';
        currentPlayer = 1;
    }
}

void resetBoard() {

    char value = '1';

    for(int i = 0; i < 3; i++) {

        for(int j = 0; j < 3; j++) {

            board[i][j] = value++;
        }
    }
}

int main() {

    char replay;

    do {

        resetBoard();

        currentPlayer = 1;
        currentMarker = 'X';

        int playerWon = 0;
        int slot;

        for(int i = 0; i < 9; i++) {

            drawBoard();

            cout << "Player " << currentPlayer
                 << " enter your slot: ";

            cin >> slot;

            if(slot < 1 || slot > 9) {

                cout << "Invalid Slot! Try Again.\n";
                i--;
                continue;
            }

            if(!placeMarker(slot)) {

                cout << "Slot Already Occupied! Try Again.\n";
                i--;
                continue;
            }

            playerWon = winner();

            if(playerWon == 1 || playerWon == 2) {

                drawBoard();

                cout << "Player "
                     << playerWon
                     << " Wins!\n";

                break;
            }

            switchPlayer();

            if(i == 8) {

                drawBoard();

                cout << "Game Draw!\n";
            }
        }

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while(replay == 'Y' || replay == 'y');

    cout << "Exiting Game...\n";

    return 0;
}