#include <iostream>
using namespace std;

char board[3][3];
char player;

void resetBoard()
{
    char ch = '1';

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = ch++;
        }
    }

    player = 'X';
}

void displayBoard()
{
    cout << endl;

    for (int i = 0; i < 3; i++)
    {
        cout << " ";

        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << endl;

        if (i < 2)
            cout << "---|---|---" << endl;
    }

    cout << endl;
}

bool placeMark(int choice)
{
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (choice < 1 || choice > 9)
        return false;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return false;

    board[row][col] = player;
    return true;
}

bool checkWin()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;

        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

bool checkDraw()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

void changePlayer()
{
    if (player == 'X')
        player = 'O';
    else
        player = 'X';
}

int main()
{
    char again;

    do
    {
        resetBoard();

        while (true)
        {
            displayBoard();

            int choice;

            cout << "Player " << player << " Enter Position (1-9): ";
            cin >> choice;

            if (!placeMark(choice))
            {
                cout << "Invalid Move.\n";
                continue;
            }

            if (checkWin())
            {
                displayBoard();
                cout << "Player " << player << " Wins!\n";
                break;
            }

            if (checkDraw())
            {
                displayBoard();
                cout << "Game Draw!\n";
                break;
            }

            changePlayer();
        }

        cout << "Play Again? (Y/N): ";
        cin >> again;

    } while (again == 'Y' || again == 'y');

    cout << "Thank You!\n";

    return 0;
}
