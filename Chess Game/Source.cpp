#include<iostream>
#include<cstdlib>
#include<cmath>
using namespace std;

void start();
void nextmove();
void saveking();

//Functions for the movements of pieces:
int king(int, int);
int rock(int, int);
int knight(int, int);
int bishop(int, int);
int queen(int, int);

int main()
{
	start();
	return 0;
}


//Function to start one of the games.
void start()
{
	cout << "	    CHESS GAME\n " << endl;

	int i = 35;

	char chess[18][18] = {
	{' ', '1', '2', '3', '4', '5', '6', '7', '8'},
	{'1', 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
	{'2', 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
	{'3', ' ', '.', ' ', '.', ' ', '.', ' ', '.'},
	{'4', '.', ' ', '.', ' ', '.', ' ', '.', ' '},		//Sample chess board at the start of the game.
	{'5', ' ', '.', ' ', '.', ' ', '.', ' ', '.'},
	{'6', '.', ' ', '.', ' ', '.', ' ', '.', ' '},
	{'7', 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
	{'8', 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
	};

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			cout << " " << chess[i][j] << " ";
			if (i != 0)
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
	}

	cout << "\nWhich game do you want to play ?(1 or 2) \n1.Your Next Move \n2.Save The King" << endl;
	cin >> i;

	if (i == 1)
	{
		nextmove();
	}
	else if (i == 2)
	{
		saveking();
	}

}

//Function for the first type of game. NEXT MOVE GAME
void nextmove()
{
	int i, x, y;
	cout << "Choose your piece\n1.King\n2.Queen\n3.Bishop\n4.Rock\n5.Knight" << endl;;
	cin >> i;

label:
	cout << "What initial position do you want for your piece (row and column) ?" << endl;
	cin >> x >> y;

	if (x > 8 || y > 8)
	{
		goto label;
	}

	if (i == 1)
	{
		king(x, y);
	}
	else if (i == 4)
	{
		rock(x, y);
	}
	else if (i == 5)
	{
		knight(x, y);
	}
	else if (i == 3)
	{
		bishop(x, y);
	}
	else if (i == 2)
	{
		queen(x, y);
	}


}

//Function for output and movement of the king
int king(int x, int y)
{
	string board[18][18] = {
	{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
	{"1", " ", " ", " ", " ", " ", " ", " ", " "},
	{"2", " ", " ", " ", " ", " ", " ", " ", " "},
	{"3", " ", " ", " ", " ", " ", " ", " ", " "},
	{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
	{"5", " ", " ", " ", " ", " ", " ", " ", " "},
	{"6", " ", " ", " ", " ", " ", " ", " ", " "},
	{"7", " ", " ", " ", " ", " ", " ", " ", " "},
	{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};



	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{

			board[x][y] = "K";

			cout << " " << board[i][j] << " ";

			if (i != 0)									//Dispalying King and grid.
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
		board[x][y] = " ";
	}

	int i = 1;


	while (i != 0)
	{
		cout << "Enter 0 to end the game." << endl;
		cout << "Choose your move." << endl << endl;
		cout << "The next possible moves for the king are: " << endl;
		cout << "1.Block: " << x + 1 << " " << y << endl;
		cout << "2.Block: " << x + 1 << " " << y + 1 << endl;
		cout << "3.Block: " << x << " " << y + 1 << endl;

		cout << "4.Block: " << x - 1 << " " << y << endl;
		cout << "5.Block: " << x - 1 << " " << y - 1 << endl;			//Potential moving spots
		cout << "6.Block: " << x << " " << y - 1 << endl;

		cout << "7.Block: " << x - 1 << " " << y + 1 << endl;
		cout << "8.Block: " << x + 1 << " " << y - 1 << endl;
	label:
		cout << "Enter your choice:";
		cin >> i;

		switch (i)
		{
		case 0:
			return 0;
			break;
		case 1:
			x = x + 1;
			board[x][y] = "K";
			break;
		case 2:
			x = x + 2, y = y + 1;
			board[x][y] = "K";
			break;
		case 3:
			y = y + 1;
			board[x][y] = "K";
			break;
		case 4:
			x = x - 1;
			board[x][y] = "K";
			break;
		case 5:
			x = x - 1, y = y - 1;
			board[x][y] = "K";
			break;
		case 6:
			y = y - 1;
			board[x][y] = "K";
			break;
		case 7:
			x = x - 1, y = y + 1;
			board[x][y] = "K";
			break;
		case 8:
			x = x + 1, y = y - 1;
			board[x][y] = "K";
			break;

		}

		if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
		{
			cout << endl << "Enter a valid move." << endl;
			goto label;
		}

		for (int i = 0; i < 9; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				cout << " " << board[i][j] << " ";

				if (i != 0)									//Dispalying King and grid.
				{
					cout << "|";
				}
				else if (i == 0)
				{
					cout << " ";
				}
			}
			cout << endl << "   ---------------------------------" << endl;

		}
		board[x][y] = " ";

	}


	return 0;
}

//Function for movement of rock
int rock(int x, int y)
{
	string board[18][18] = {
	{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
	{"1", " ", " ", " ", " ", " ", " ", " ", " "},
	{"2", " ", " ", " ", " ", " ", " ", " ", " "},
	{"3", " ", " ", " ", " ", " ", " ", " ", " "},
	{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
	{"5", " ", " ", " ", " ", " ", " ", " ", " "},
	{"6", " ", " ", " ", " ", " ", " ", " ", " "},
	{"7", " ", " ", " ", " ", " ", " ", " ", " "},
	{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{

			board[x][y] = "R";

			cout << " " << board[i][j] << " ";

			if (i != 0)									//Dispalying Rock and grid.
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
		board[x][y] = " ";
	}

	int i = 1;


	while (i != 0)
	{
		cout << "Enter 00 to end the game." << endl;
		cout << "Choose your move." << endl << endl;
		cout << "The next possible moves for the Rock are: " << endl;

		for (int i = x; i < 9; i++)
		{
			if (x != i)
				cout << "Block: " << i << " " << y << endl;
		}
		for (int i = y; i < 9; i++)								//Displaying the next possible moves on grid and menu.
		{
			if (y != i)
				cout << "Block: " << x << " " << i << endl;
		}
		for (int i = x; i > 0; i--)
		{
			if (x != i)
				cout << "Block: " << i << " " << y << endl;
		}
		for (int i = y; i > 0; i--)
		{
			if (y != i)
			{
				cout << "Block: " << x << " " << i << endl;
			}

		}



	label:
		cout << "Enter your choice of new row and column:";
		cin >> x;
		cin >> y;

		if (x == 0 && y == 0)
		{
			return 0;
		}

		board[x][y] = "R";

		if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
		{
			cout << endl << "Enter a valid move." << endl;
			goto label;
		}

		for (int i = 0; i < 9; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				cout << " " << board[i][j] << " ";

				if (i != 0)									//Dispalying new place of rock and grid.
				{
					cout << "|";
				}
				else if (i == 0)
				{
					cout << " ";
				}
			}
			cout << endl << "   ---------------------------------" << endl;

		}
		board[x][y] = " ";

	}


	return 0;
}

int knight(int x, int y)
{

	string board[18][18] = {
	{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
	{"1", " ", " ", " ", " ", " ", " ", " ", " "},
	{"2", " ", " ", " ", " ", " ", " ", " ", " "},
	{"3", " ", " ", " ", " ", " ", " ", " ", " "},
	{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
	{"5", " ", " ", " ", " ", " ", " ", " ", " "},
	{"6", " ", " ", " ", " ", " ", " ", " ", " "},
	{"7", " ", " ", " ", " ", " ", " ", " ", " "},
	{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{

			board[x][y] = "N";

			cout << " " << board[i][j] << " ";

			if (i != 0)									//Dispalying knight and grid.
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
		board[x][y] = " ";
	}

	int i = 1;


	while (i != 0)
	{
		cout << "Enter 00 to end the game." << endl;
		cout << "Choose your move." << endl << endl;
		cout << "The next possible moves for the Knight are: " << endl;

		//Displaying the next possible moves for the knight.

		if (x - 2 >= 0 && y + 1 >= 0 && x - 2 <= 8 && y + 1 <= 8)
			cout << "Block " << x - 2 << " " << y + 1 << endl;
		if (x - 2 >= 0 && y - 1 >= 0 && x - 2 <= 8 && y - 1 <= 8)
			cout << "Block " << x - 2 << " " << y - 1 << endl;
		if (x + 2 >= 0 && y + 1 >= 0 && x + 2 <= 8 && y + 1 <= 8)
			cout << "Block " << x + 2 << " " << y + 1 << endl;
		if (x + 2 >= 0 && y - 1 >= 0 && x + 2 <= 8 && y - 1 <= 8)
			cout << "Block " << x + 2 << " " << y - 1 << endl;
		if (x + 1 >= 0 && y + 2 >= 0 && x + 1 <= 8 && y + 2 <= 8)
			cout << "Block " << x + 1 << " " << y + 2 << endl;
		if (x - 1 >= 0 && y + 2 >= 0 && x - 1 <= 8 && y + 2 <= 8)
			cout << "Block " << x - 1 << " " << y + 2 << endl;
		if (x + 1 >= 0 && y - 2 >= 0 && x + 1 <= 8 && y - 2 <= 8)
			cout << "Block " << x + 1 << " " << y - 2 << endl;
		if (x - 1 >= 0 && y - 2 >= 0 && x - 1 <= 8 && y - 2 <= 8)
			cout << "Block " << x - 1 << " " << y - 2 << endl;


	label:
		cout << "Enter your choice of new row and column:";
		cin >> x;
		cin >> y;

		if (x == 0 && y == 0)
		{
			return 0;
		}

		board[x][y] = "N";

		if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
		{
			cout << endl << "Enter a valid move." << endl;
			goto label;
		}

		for (int i = 0; i < 9; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				cout << " " << board[i][j] << " ";

				if (i != 0)									//Dispalying new place of knight and grid.
				{
					cout << "|";
				}
				else if (i == 0)
				{
					cout << " ";
				}
			}
			cout << endl << "   ---------------------------------" << endl;

		}
		board[x][y] = " ";

	}


	return 0;

}

int bishop(int x, int y)
{

	string board[18][18] = {
	{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
	{"1", " ", " ", " ", " ", " ", " ", " ", " "},
	{"2", " ", " ", " ", " ", " ", " ", " ", " "},
	{"3", " ", " ", " ", " ", " ", " ", " ", " "},
	{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
	{"5", " ", " ", " ", " ", " ", " ", " ", " "},
	{"6", " ", " ", " ", " ", " ", " ", " ", " "},
	{"7", " ", " ", " ", " ", " ", " ", " ", " "},
	{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{

			board[x][y] = "B";

			cout << " " << board[i][j] << " ";

			if (i != 0)									//Dispalying Bishop and grid.
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
		board[x][y] = " ";
	}

	int i = 1;


	while (i != 0)
	{
		cout << "Enter 00 to end the game." << endl;
		cout << "Choose your move." << endl << endl;
		cout << "The next possible moves for the Bishop are: " << endl;

		//Displaying the next possible moves for the Bishop.

		for (int i = x - 1, j = y; i > 0 && j < 8; i--)
		{
			cout << "Block: " << i << " " << --j << endl;

		}
		for (int i = x + 1, j = y; i <= 8 && j > 1; i++)
		{
			cout << "Block: " << i << " " << --j << endl;

		}
		for (int i = x + 1, j = y; i < 8 && j>1; i++)
		{
			cout << "Block: " << --j << " " << i << endl;

		}
		for (int i = x + 1, j = y; i <= 8 && j < 8; i++)
		{
			cout << "Block: " << i << " " << ++j << endl;

		}



	label:
		cout << "Enter your choice of new row and column:";
		cin >> x;
		cin >> y;

		if (x == 0 && y == 0)
		{
			return 0;
		}

		board[x][y] = "B";

		if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
		{
			cout << endl << "Enter a valid move." << endl;
			goto label;
		}

		for (int i = 0; i < 9; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				cout << " " << board[i][j] << " ";

				if (i != 0)									//Dispalying new place of bishop and grid.
				{
					cout << "|";
				}
				else if (i == 0)
				{
					cout << " ";
				}
			}
			cout << endl << "   ---------------------------------" << endl;

		}
		board[x][y] = " ";

	}


	return 0;


}

int queen(int x, int y)
{

	string board[18][18] = {
	{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
	{"1", " ", " ", " ", " ", " ", " ", " ", " "},
	{"2", " ", " ", " ", " ", " ", " ", " ", " "},
	{"3", " ", " ", " ", " ", " ", " ", " ", " "},
	{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
	{"5", " ", " ", " ", " ", " ", " ", " ", " "},
	{"6", " ", " ", " ", " ", " ", " ", " ", " "},
	{"7", " ", " ", " ", " ", " ", " ", " ", " "},
	{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};

	for (int i = 0; i < 9; i++)
	{
		for (int j = 0; j < 9; j++)
		{

			board[x][y] = "Q";

			cout << " " << board[i][j] << " ";

			if (i != 0)									//Dispalying Queen and grid.
			{
				cout << "|";
			}
			else if (i == 0)
			{
				cout << " ";
			}
		}
		cout << endl << "   ---------------------------------" << endl;
		board[x][y] = " ";
	}

	int i = 1;


	while (i != 0)
	{
		cout << "Enter 00 to end the game." << endl;
		cout << "Choose your move." << endl << endl;
		cout << "The next possible moves for the Queen are: " << endl;

		//Displaying the next possible moves for the Queen.

		cout << endl << "MOVES IN THE DIAGONAL: " << endl;

		for (int i = x - 1, j = y; i > 0 && j < 8; i--)
		{
			cout << "Block: " << i << " " << --j << endl;

		}
		for (int i = x + 1, j = y; i <= 8 && j > 1; i++)
		{
			cout << "Block: " << i << " " << --j << endl;

		}
		for (int i = x + 1, j = y; i < 8 && j>1; i++)
		{
			cout << "Block: " << --j << " " << i << endl;

		}
		for (int i = x + 1, j = y; i <= 8 && j < 8; i++)
		{
			cout << "Block: " << i << " " << ++j << endl;

		}

		cout << endl << "MOVES IN A STRAIGHT LINE: " << endl;

		for (int i = x; i < 9; i++)
		{
			if (x != i)
				cout << "Block: " << i << " " << y << endl;
		}
		for (int i = y; i < 9; i++)								//Displaying the next possible moves.
		{
			if (y != i)
				cout << "Block: " << x << " " << i << endl;
		}
		for (int i = x; i > 0; i--)
		{
			if (x != i)
				cout << "Block: " << i << " " << y << endl;
		}
		for (int i = y; i > 0; i--)
		{
			if (y != i)
			{
				cout << "Block: " << x << " " << i << endl;
			}

		}



	label:
		cout << "Enter your choice of new row and column:";
		cin >> x;
		cin >> y;

		if (x == 0 && y == 0)
		{
			return 0;
		}

		board[x][y] = "Q";

		if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
		{
			cout << endl << "Enter a valid move." << endl;
			goto label;
		}

		for (int i = 0; i < 9; i++)
		{
			for (int j = 0; j < 9; j++)
			{
				cout << " " << board[i][j] << " ";

				if (i != 0)									//Dispalying new place of Queen and grid.
				{
					cout << "|";
				}
				else if (i == 0)
				{
					cout << " ";
				}
			}
			cout << endl << "   ---------------------------------" << endl;

		}
		board[x][y] = " ";

	}


	return 0;


}

void saveking()
{
	string board[18][18] = {
		{" ", "1", "2", "3", "4", "5", "6", "7", "8"},
		{"1", " ", " ", " ", " ", " ", " ", " ", " "},
		{"2", " ", " ", " ", " ", " ", " ", " ", " "},
		{"3", " ", " ", " ", " ", " ", " ", " ", " "},
		{"4", " ", " ", " ", " ", " ", " ", " ", " "},		//chess board for piece.
		{"5", " ", " ", " ", " ", " ", " ", " ", " "},
		{"6", " ", " ", " ", " ", " ", " ", " ", " "},
		{"7", " ", " ", " ", " ", " ", " ", " ", " "},
		{"8", " ", " ", " ", " ", " ", " ", " ", " "}
	};
	int i, x, y, c, d;

	x = rand() % 8;
	y = rand() % 8;

	c = rand() % 7;
	d = rand() % 7;

	cout << "What piece do you want to play with ?" << endl;
	cout << "1.Queen" << endl;
	cout << "2.Knights" << endl;
	cout << "3.Bishops" << endl;
	cout << "4.Rocks" << endl;

	cin >> i;


	//
	while (i != 0)
	{
		cout << "Enter 0 to end the game." << endl;
		cout << "Choose your move." << endl << endl;

		if (i == 1)
		{

			for (int i = 0; i < 9; i++)
			{
				for (int j = 0; j < 9; j++)
				{

					board[x][y] = "Q";
					board[d][c] = "K";

					cout << " " << board[i][j] << " ";

					if (i != 0)									//Dispalying Bishop and grid.
					{
						cout << "|";
					}
					else if (i == 0)
					{
						cout << " ";
					}
				}
				cout << endl << "   ---------------------------------" << endl;

			}
			board[x][y] = " ";
			board[d][c] = " ";

			while (i != 0)
			{


				//Movement of the Queen.
				cout << "Enter 00 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the Queen are: " << endl;

				//Displaying the next possible moves for the Queen.

				cout << endl << "MOVES IN THE DIAGONAL: " << endl;

				for (int i = x - 1, j = y; i > 0 && j < 8; i--)
				{
					cout << "Block: " << i << " " << --j << endl;

				}
				for (int i = x + 1, j = y; i <= 8 && j > 1; i++)
				{
					cout << "Block: " << i << " " << --j << endl;

				}
				for (int i = x + 1, j = y; i < 8 && j>1; i++)
				{
					cout << "Block: " << --j << " " << i << endl;

				}
				for (int i = x + 1, j = y; i <= 8 && j < 8; i++)
				{
					cout << "Block: " << i << " " << ++j << endl;

				}

				cout << endl << "MOVES IN A STRAIGHT LINE: " << endl;

				for (int i = x; i < 9; i++)
				{
					if (x != i)
						cout << "Block: " << i << " " << y << endl;
				}
				for (int i = y; i < 9; i++)								//Displaying the next possible moves.
				{
					if (y != i)
						cout << "Block: " << x << " " << i << endl;
				}
				for (int i = x; i > 0; i--)
				{
					if (x != i)
						cout << "Block: " << i << " " << y << endl;
				}
				for (int i = y; i > 0; i--)
				{
					if (y != i)
					{
						cout << "Block: " << x << " " << i << endl;
					}

				}



			label:
				cout << "Enter your choice of new row and column:";
				cin >> x;
				cin >> y;

				if (x == 0 && y == 0)
				{
					exit(0);
				}

				//board[x][y] = "Q";
				//board[d][c] = "K";

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "Q";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying new place of Queen and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";

				cout << "Enter 0 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the king are: " << endl;
				cout << "1.Block: " << d + 1 << " " << c << endl;
				cout << "2.Block: " << c + 1 << " " << c + 1 << endl;
				cout << "3.Block: " << c << " " << c + 1 << endl;

				cout << "4.Block: " << d - 1 << " " << c << endl;
				cout << "5.Block: " << d - 1 << " " << c - 1 << endl;			//Potential moving spots
				cout << "6.Block: " << d << " " << c - 1 << endl;

				cout << "7.Block: " << d - 1 << " " << c + 1 << endl;
				cout << "8.Block: " << d + 1 << " " << c - 1 << endl;
			label2:
				cout << "Enter your choice:";
				cin >> i;

				switch (i)
				{
				case 0:
					exit(0);
					break;
				case 1:
					d = d + 1;
					board[d][c] = "K";
					break;
				case 2:
					d = d + 2, c = c + 1;
					board[d][c] = "K";
					break;
				case 3:
					c = c + 1;
					board[d][c] = "K";
					break;
				case 4:
					d = d - 1;
					board[d][c] = "K";
					break;
				case 5:
					d = d - 1, c = c - 1;
					board[d][c] = "K";
					break;
				case 6:
					c = c - 1;
					board[d][c] = "K";
					break;
				case 7:
					d = d - 1, c = c + 1;
					board[d][c] = "K";
					break;
				case 8:
					d = d + 1, c = c - 1;
					board[d][c] = "K";
					break;

				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label2;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "Q";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying King and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";
			}
		}

		if (i == 2)
		{
			for (int i = 0; i < 9; i++)
			{
				for (int j = 0; j < 9; j++)
				{

					board[x][y] = "N";
					board[d][c] = "K";

					cout << " " << board[i][j] << " ";

					if (i != 0)									//Dispalying knight and grid.
					{
						cout << "|";
					}
					else if (i == 0)
					{
						cout << " ";
					}
				}
				cout << endl << "   ---------------------------------" << endl;
				board[x][y] = " ";
				board[d][c] = " ";
			}

			int i = 1;


			while (i != 0)
			{
				cout << "Enter 00 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the Knight are: " << endl;

				//Displaying the next possible moves for the knight.

				if (x - 2 >= 0 && y + 1 >= 0 && x - 2 <= 8 && y + 1 <= 8)
					cout << "Block " << x - 2 << " " << y + 1 << endl;
				if (x - 2 >= 0 && y - 1 >= 0 && x - 2 <= 8 && y - 1 <= 8)
					cout << "Block " << x - 2 << " " << y - 1 << endl;
				if (x + 2 >= 0 && y + 1 >= 0 && x + 2 <= 8 && y + 1 <= 8)
					cout << "Block " << x + 2 << " " << y + 1 << endl;
				if (x + 2 >= 0 && y - 1 >= 0 && x + 2 <= 8 && y - 1 <= 8)
					cout << "Block " << x + 2 << " " << y - 1 << endl;
				if (x + 1 >= 0 && y + 2 >= 0 && x + 1 <= 8 && y + 2 <= 8)
					cout << "Block " << x + 1 << " " << y + 2 << endl;
				if (x - 1 >= 0 && y + 2 >= 0 && x - 1 <= 8 && y + 2 <= 8)
					cout << "Block " << x - 1 << " " << y + 2 << endl;
				if (x + 1 >= 0 && y - 2 >= 0 && x + 1 <= 8 && y - 2 <= 8)
					cout << "Block " << x + 1 << " " << y - 2 << endl;
				if (x - 1 >= 0 && y - 2 >= 0 && x - 1 <= 8 && y - 2 <= 8)
					cout << "Block " << x - 1 << " " << y - 2 << endl;


				//label:
				cout << "Enter your choice of new row and column:";
				cin >> x;
				cin >> y;

				if (x == 0 && y == 0)
				{
					exit;
				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{

						board[d][c] = "K";
						board[x][y] = "N";

						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying King and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;
					board[x][y] = " ";
					board[d][c] = " ";
				}

				int i = 1;



				cout << "Enter 0 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the king are: " << endl;
				cout << "1.Block: " << d + 1 << " " << c << endl;
				cout << "2.Block: " << d + 1 << " " << c + 1 << endl;
				cout << "3.Block: " << d << " " << c + 1 << endl;

				cout << "4.Block: " << d - 1 << " " << c << endl;
				cout << "5.Block: " << d - 1 << " " << c - 1 << endl;			//Potential moving spots
				cout << "6.Block: " << d << " " << c - 1 << endl;

				cout << "7.Block: " << d - 1 << " " << c + 1 << endl;
				cout << "8.Block: " << d + 1 << " " << c - 1 << endl;
				//label:
				cout << "Enter your choice:";
				cin >> i;

				switch (i)
				{
				case 0:
					exit;
					break;
				case 1:
					d = d + 1;
					board[d][c] = "K";
					break;
				case 2:
					d = d + 2, c = c + 1;
					board[d][c] = "K";
					break;
				case 3:
					c = c + 1;
					board[d][c] = "K";
					break;
				case 4:
					d = d - 1;
					board[d][c] = "K";
					break;
				case 5:
					d = d - 1, c = c - 1;
					board[d][c] = "K";
					break;
				case 6:
					c = c - 1;
					board[d][c] = "K";
					break;
				case 7:
					d = d - 1, c = c + 1;
					board[d][c] = "K";
					break;
				case 8:
					d = d + 1, c = c - 1;
					board[d][c] = "K";
					break;

				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{

						board[x][y] = "N";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying King and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";


			}
		}
		if (i == 3)
		{
			for (int i = 0; i < 9; i++)
			{
				for (int j = 0; j < 9; j++)
				{

					board[x][y] = "B";
					board[d][c] = "K";

					cout << " " << board[i][j] << " ";

					if (i != 0)									//Dispalying Bishop and grid.
					{
						cout << "|";
					}
					else if (i == 0)
					{
						cout << " ";
					}
				}
				cout << endl << "   ---------------------------------" << endl;
				board[x][y] = " ";
				board[d][c] = " ";
			}

			int i = 1;


			while (i != 0)
			{
				cout << "Enter 00 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the Bishop are: " << endl;

				//Displaying the next possible moves for the Bishop.

				for (int i = x - 1, j = y; i > 0 && j < 8; i--)
				{
					cout << "Block: " << i << " " << --j << endl;

				}
				for (int i = x + 1, j = y; i <= 8 && j > 1; i++)
				{
					cout << "Block: " << i << " " << --j << endl;

				}
				for (int i = x + 1, j = y; i < 8 && j>1; i++)
				{
					cout << "Block: " << --j << " " << i << endl;

				}
				for (int i = x + 1, j = y; i <= 8 && j < 8; i++)
				{
					cout << "Block: " << i << " " << ++j << endl;

				}



				//label:
				cout << "Enter your choice of new row and column:";
				cin >> x;
				cin >> y;

				if (x == 0 && y == 0)
				{
					exit;
				}



				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "B";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying new place of bishop and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";

				int i = 1;



				cout << "Enter 0 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the king are: " << endl;
				cout << "1.Block: " << d + 1 << " " << c << endl;
				cout << "2.Block: " << d + 1 << " " << c + 1 << endl;
				cout << "3.Block: " << d << " " << c + 1 << endl;

				cout << "4.Block: " << d - 1 << " " << c << endl;
				cout << "5.Block: " << d - 1 << " " << c - 1 << endl;			//Potential moving spots
				cout << "6.Block: " << d << " " << c - 1 << endl;

				cout << "7.Block: " << d - 1 << " " << c + 1 << endl;
				cout << "8.Block: " << d + 1 << " " << c - 1 << endl;
				//label:
				cout << "Enter your choice:";
				cin >> i;

				switch (i)
				{
				case 0:
					exit;
					break;
				case 1:
					d = d + 1;
					board[d][c] = "K";
					break;
				case 2:
					d = d + 2, c = c + 1;
					board[d][c] = "K";
					break;
				case 3:
					y = y + 1;
					board[d][c] = "K";
					break;
				case 4:
					d = d - 1;
					board[d][c] = "K";
					break;
				case 5:
					d = d - 1, c = c - 1;
					board[d][c] = "K";
					break;
				case 6:
					c = c - 1;
					board[d][c] = "K";
					break;
				case 7:
					d = d - 1, c = c + 1;
					board[d][c] = "K";
					break;
				case 8:
					d = d + 1, c = c - 1;
					board[d][c] = "K";
					break;

				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "B";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying King and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";

			}

		}
		if (i == 4)
		{
			for (int i = 0; i < 9; i++)
			{
				for (int j = 0; j < 9; j++)
				{

					board[x][y] = "R";
					board[d][c] = "K";

					cout << " " << board[i][j] << " ";

					if (i != 0)									//Dispalying Rock and grid.
					{
						cout << "|";
					}
					else if (i == 0)
					{
						cout << " ";
					}
				}
				cout << endl << "   ---------------------------------" << endl;
				board[x][y] = " ";
				board[d][c] = " ";
			}

			int i = 1;


			while (i != 0)
			{
				cout << "Enter 00 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the Rock are: " << endl;

				for (int i = x; i < 9; i++)
				{
					if (x != i)
						cout << "Block: " << i << " " << y << endl;
				}
				for (int i = y; i < 9; i++)								//Displaying the next possible moves on grid and menu.
				{
					if (y != i)
						cout << "Block: " << x << " " << i << endl;
				}
				for (int i = x; i > 0; i--)
				{
					if (x != i)
						cout << "Block: " << i << " " << y << endl;
				}
				for (int i = y; i > 0; i--)
				{
					if (y != i)
					{
						cout << "Block: " << x << " " << i << endl;
					}

				}



				//label:
				cout << "Enter your choice of new row and column:";
				cin >> x;
				cin >> y;

				if (x == 0 && y == 0)
				{
					exit;
				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "R";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying new place of rock and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";

				int i = 1;



				cout << "Enter 0 to end the game." << endl;
				cout << "Choose your move." << endl << endl;
				cout << "The next possible moves for the king are: " << endl;
				cout << "1.Block: " << d + 1 << " " << c << endl;
				cout << "2.Block: " << d + 1 << " " << c + 1 << endl;
				cout << "3.Block: " << d << " " << c + 1 << endl;

				cout << "4.Block: " << d - 1 << " " << c << endl;
				cout << "5.Block: " << d - 1 << " " << c - 1 << endl;			//Potential moving spots
				cout << "6.Block: " << d << " " << c - 1 << endl;

				cout << "7.Block: " << d - 1 << " " << c + 1 << endl;
				cout << "8.Block: " << d + 1 << " " << c - 1 << endl;
				//label:
				cout << "Enter your choice:";
				cin >> i;

				switch (i)
				{
				case 0:
					exit;
					break;
				case 1:
					d = d + 1;
					board[d][c] = "K";
					break;
				case 2:
					d = d + 2, c = c + 1;
					board[d][c] = "K";
					break;
				case 3:
					c = c + 1;
					board[d][c] = "K";
					break;
				case 4:
					d = d - 1;
					board[d][c] = "K";
					break;
				case 5:
					d = d - 1, c = c - 1;
					board[d][c] = "K";
					break;
				case 6:
					c = c - 1;
					board[d][c] = "K";
					break;
				case 7:
					d = d - 1, c = c + 1;
					board[d][c] = "K";
					break;
				case 8:
					d = d + 1, c = c - 1;
					board[d][c] = "K";
					break;

				}

				if (x >= 9 || x <= 0 || y >= 9 || y <= 0)
				{
					cout << endl << "Enter a valid move." << endl;
					goto label;
				}

				for (int i = 0; i < 9; i++)
				{
					for (int j = 0; j < 9; j++)
					{
						board[x][y] = "R";
						board[d][c] = "K";
						cout << " " << board[i][j] << " ";

						if (i != 0)									//Dispalying King and grid.
						{
							cout << "|";
						}
						else if (i == 0)
						{
							cout << " ";
						}
					}
					cout << endl << "   ---------------------------------" << endl;

				}
				board[x][y] = " ";
				board[d][c] = " ";

			}
		}
	}
}