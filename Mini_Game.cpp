#include <iostream>
using namespace std;

char board[3][3];

// Initialize board
void initializeBoard()
{
    char ch = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = ch++;
        }
    }
}

// Display board
void displayBoard()
{
    cout << "\n";
    for(int i = 0; i < 3; i++)
    {
        cout << " ";

        for(int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if(j < 2)
                cout << " | ";
        }

        if(i < 2)
            cout << "\n-----------\n";
    }
    cout << "\n";
}

// Check winner
bool checkWinner()
{
    // Rows
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return true;
    }

    // Columns
    for(int i = 0; i < 3; i++)
    {
        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return true;
    }

    // Diagonals
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return true;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return true;

    return false;
}

// Check draw
bool checkDraw()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

// Place move
bool placeMove(int position, char player)
{
    if(position < 1 || position > 9)
        return false;

    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    if(board[row][col] == 'X' || board[row][col] == 'O')
        return false;

    board[row][col] = player;
    return true;
}

int main()
{
    char replay;

    do
    {
        initializeBoard();

        char player = 'X';
        int position;

        while(true)
        {
            displayBoard();

            cout << "\nPlayer " << player
                 << ", Enter Position (1-9): ";

            cin >> position;

            if(!placeMove(position, player))
            {
                cout << "\nInvalid Move! Try Again.\n";
                continue;
            }

            if(checkWinner())
            {
                displayBoard();
                cout << "\nPlayer " << player
                     << " Wins!\n";
                break;
            }

            if(checkDraw())
            {
                displayBoard();
                cout << "\nGame Draw!\n";
                break;
            }

            player = (player == 'X') ? 'O' : 'X';
        }

        cout << "\nPlay Again? (Y/N): ";
        cin >> replay;

    } while(replay == 'Y' || replay == 'y');

    cout << "\nThank You for Playing!\n";

    return 0;
}
