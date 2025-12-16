// Tic-Tac-Toe.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
//Declare 3x3 board array 
//Declare boardState = PLAY
//Declare player1_token = 'X'
//Declare player2_token = 'O'

//Call initializeBoard(board)
//Call displayBoard(board)

//While boardState is PLAY
//Call placeToken(player1_token, board)
	//Call displayBoard(board)
	//boardState = getBoardState(player1_token, board)
	//If boardState is not PLAY,
		//Break loop
//Call placeToken(player2_token, board)
//Call displayBoard(board)
//BoardState = getBoardState(player2_token, board)
//End While

//If boardState is X_WIN
	//Display "Player 1 wins!"
//Else If boardState is O_WIN
//Display "Player 2 wins!"
//Else
	//Display "Game is a tie!"
//End Program




#include <iostream>
using namespace std;

const int SIZE = 3;

enum BoardState { PLAY, X_WIN, O_WIN, TIE };
enum CheckResult { SPACE_LEFT, NO_SPACE, WINNER };

void initializeBoard(char board[SIZE][SIZE])
{
	for (int i = 0; i < SIZE; i++)
		for (int j = 0; j < SIZE; j++)
			board[i][j] = '*';
}

void displayBoard(const char board[SIZE][SIZE])
{
	cout << " 1 2 3\n";
	for (int i = 0; i < SIZE; i++)
	{
		cout << i + 1 << " ";
		for (int j = 0; j < SIZE; j++)
			cout << board[i][j] << " ";
		cout << endl;
	}
}

void getLocation(int& row, int& col, const char board[SIZE][SIZE])
{
	do
	{
		cout << "Enter row (1-3): ";
		cin >> row;
		cout << "Enter column (1-3): ";
		cin >> col;
		row--; col--;
	} while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != '*');
}

void placeToken(char token, char board[SIZE][SIZE])
{
	int row, col;
	getLocation(row, col, board);
	board[row][col] = token;
}

CheckResult checkForWinner(char token, const char board[SIZE][SIZE])
{
	for (int i = 0; i < SIZE; i++)
	{
		if (board[i][0] == token && board[i][1] == token && board[i][2] == token)
			return WINNER;
		if (board[0][i] == token && board[1][i] == token && board[2][i] == token)
			return WINNER;
	}

	if (board[0][0] == token && board[1][1] == token && board[2][2] == token)
		return WINNER;
	if (board[0][2] == token && board[1][1] == token && board[2][0] == token)
		return WINNER;

	for (int i = 0; i < SIZE; i++)
		for (int j = 0; j < SIZE; j++)
			if (board[i][j] == '*')
				return SPACE_LEFT;

	return NO_SPACE;
}

BoardState getBoardState(char token, const char board[SIZE][SIZE])
{
	CheckResult result = checkForWinner(token, board);

	if (result == WINNER)
		return (token == 'X') ? X_WIN : O_WIN;
	else if (result == NO_SPACE)
		return TIE;
	else
		return PLAY;
}

int main()
{
	char board[SIZE][SIZE];
	BoardState state = PLAY;

	initializeBoard(board);
	displayBoard(board);

	while (state == PLAY)
	{
		placeToken('X', board);
		displayBoard(board);
		state = getBoardState('X', board);
		if (state != PLAY) break;

		placeToken('O', board);
		displayBoard(board);
		state = getBoardState('O', board);
	}

	if (state == X_WIN)
		cout << "Player 1 wins!\n";
	else if (state == O_WIN)
		cout << "Player 2 wins!\n";
	else
		cout << "It's a tie!\n";

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
