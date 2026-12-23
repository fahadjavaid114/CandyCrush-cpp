#include <iostream> 
#include <stdlib.h> 
#include<iomanip>
#include<fstream>
#include<ctime>
#include<chrono>
#include<thread>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;
// Terminal operations formerly relied on Windows shell commands.
void clearScreen()
{
    cout << "\033[2J\033[H";
}
void pauseForReturn()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


                                          //GLOBAL VARIABLES
//for using colours throughout the code
const string col1 = "\033[1;37m";
const string col2 = "\033[1;31m";
const string col3 = "\033[1;32m";
const string col4 = "\033[1;33m";
const string col5 = "\033[1;34m";
const string col6 = "\033[1;35m";
const string col7 = "\033[1;36m";

//declaring variables to keep name, score and declaring boards for candies
string name;
int score = 0;
char board[8][8];
char board2[10][10];
                                         //FUNCTIONS PROTOTYPES
    //common functions
void start();  //
void win();  //
void lose();  //
void case2();  //
void case3();  //
void case4();  //
void writeScore(string name, int score);  //
    //easy mode functions
void case1a();  //
void makingBoard();  //
void easyGameController();  //
void checkingMatchesScore();  //
void EmptyReplacingRandom();  //
    //hard mode functions
void case1b();  //
void makingboardb();  //
void hardGameController();  //
void checkingMatchesScore2();  //
void EmptyReplacingRandom2();  //
                                         //MAIN FUNCTION
int main()
{
	start();
	cout << "\n\n\n\n" << col4 << setw(50) << "Enter your name: " << col1;
	cin >> name;
	char choice1;
	while (1)
	{
		cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
		cout << setw(46) << "|" << col4 << "    MAIN MENU    ";
		cout << col1 << "|\n" << setw(65) << "-------------------\n";
		cout << col4 << "\n\n\n" << setw(60) << "1. Play Game\n" << setw(58) << "2. Credits\n" << setw(71) << "3. Instructions / Rules\n" << setw(56) << "4. Score\n" << setw(56) << "5. Exit\n\n";
		cout << col1 << setw(50) << "Enter choice (1-5) : ";
		cin >> choice1;
		clearScreen();
		switch (choice1)
		{
		case '1':
			int choice2;
			cout << col4 << "\n\n\n" << setw(60) << "1. Easy mode\n" << setw(61) << "2. Hard mode\n\n" << setw(45) << col1 << "Enter choice : ";
			cin >> choice2;
			clearScreen();
			if (choice2 == 1)
				case1a();
			else
				case1b();
			break;
		case '2':
			case2();
			break;
		case '3':
			case3();
			break;
		case '4':
			case4();
			break;
		case '5':
			return 0;
		}
	}
	pauseForReturn();
	return 0;
}

                                                                  //COMMON FUNCTIONS
//displaying "candy crush" for 3 seconds at start
void start()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "   CANDY CRUSH   ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(3));
	clearScreen();
}
//this function is accessed when user get to the target
void win()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "     You Win!    ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(4));
	clearScreen();
	writeScore(name, score);
	exit(0);
}
//this function is accessed when user runs out of time or moves
void lose()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "     You Lose!   ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(2));
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "    Game Over!   ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(4));
	clearScreen();
	writeScore(name, score);
	exit(0);
}
//credits
void case2()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "     CREDITS     ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	cout << col4 << "\n      Project :" << col1 << "\t Candy Crush Game\n" << col4 << "Group Members : " << col1 << " 1. M.Saad\n\t\t 2. Fahad Javaid\n" << col4 << "Language used : " << col1 << " C++\n";
	//for returning back
	cout << "\nPress any key to return to the main menu...";
	pauseForReturn();
	clearScreen();
}
//instructions
void case3()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "  INSTRUCTIONS   ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	cout << col4 << setw(35) << "To swap candies:\n";
	cout << col1 << "1)  First enter row no. and column no. of first candie, then do the same for second candie.\n";
	cout << "2)  You are only allowed to swap consecutive linear candies.\n";
	cout << col4 << setw(31) << "Scoring:\n";
	cout << col1 << "1)  For each vertical or horizontal match, you will get +10 in score.\n";
	cout << "2)  For diagonal and L-shape match, you will get +20 and +25 in score respectively.\n";
	cout << "3)  In case of horizontal, vertical or diagonal match, if 4 candies are met,it means you will have got 2 matches. So is the case for L_shape match.\n";
	cout << col4 << setw(30) << "To win:\n";
	cout << col1 << "1)  In EASY MODE, limit of moves and time is 15 and 60s respectively. If you get the target within the limits, you will win. Else, you will lose the match.\n";
	cout << "2)  In HARD MODE, limit of moves and time is 15 and 40s respectively. If you get the target within the limits, you will win. Else, you will lose the match.\n";
	cout << col4 << setw(32) << "Top Scorers:\n";
	cout << col1 << "    Enter '4' from main menu to see top three scorers.\n";

	//for returning back
	cout << "\nPress any key to return to the main menu...";
	pauseForReturn();
	clearScreen();
}
//displays score file on console
void case4()
{
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "   TOP SCORERS   ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	ifstream a("topScorers.txt");
	if (a.is_open())
	{
		string name;
		int score;
		cout << "Scores:\n";
		while (a >> name >> score)
		{
			cout << name << ": " << score << endl;
		}
		a.close();
	}
	else
	{
		cout << "Unable to open the file\n";
	}
	//for returning back
	cout << "\nPress any key to return to the main menu...";
	pauseForReturn();
	clearScreen();
}
//keeps the track of user and score
void writeScore(string name, int score)
{
	ofstream a("topScorers.txt", ios::app);
	if (a.is_open())
	{
		a << name << " " << score << endl;
		a.close();
	}
	else
	{
		cerr << "Not able to open the file." << endl;
	}
}

                                                                //FUNCTIONS FOR EASY MODE
//when user selects easy mode to play
void case1a()
{
	srand(time(0));
	//function to make board
	makingBoard();
	easyGameController();
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << " No moves left!  ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	lose();
}
//forms the board of candies
void makingBoard()
{
	bool gen = 1;
	while (gen == 1)
	{
		bool t = 1;
		int entry;
		for (int i = 0; i < 8; i++)
			for (int j = 0; j < 8; j++)
			{
				entry = rand() % 5;
				switch (entry)
				{
				case 0:
					board[i][j] = '@';
					break;
				case 1:
					board[i][j] = '&';
					break;
				case 2:
					board[i][j] = '*';
					break;
				case 3:
					board[i][j] = '%';
					break;
				case 4:
					board[i][j] = '$';
					break;
				}
			}

		//Check for matches if already exist
		for (int i = 0; i < 8; i++)
		{
			for (int j = 0; j < 8; j++)
			{
				if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] || board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] || board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] || board[i][j] == board[i - 1][j - 1] && board[i][j] == board[i - 2][j - 2])
				{
					t = 0;
				}
			}
		}
		if (t == 0) {
			gen = 1;
		}
		else {
			gen = 0;
		}
	}
}
//keeps updating the board and checking time and moves
void easyGameController()
{
	time_t start_time, current_time;
	double elapsed_time;
	start_time = time(NULL);

	for (int i = 15; i > 0; i--)
	{
		current_time = time(NULL);
		elapsed_time = difftime(current_time, start_time);

		if (elapsed_time >= 60)
		{
			cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
			cout << setw(46) << "|" << col4 << "    Time's up!   ";
			cout << col1 << "|\n" << setw(65) << "-------------------\n";
			this_thread::sleep_for(chrono::seconds(3));
			clearScreen();
			lose();
		}

		cout << "\n";
		cout << col4 << setw(39) << "Score: " << score << "       Target: 70" << "       Moves: " << i << "       Time: " << 60 - elapsed_time << "\n\n";
		cout << setw(39);
		for (int i = 0; i < 8; i++)
			cout << col1 << i + 1 << "\t";
		cout << "\n\n\n\n";
		for (int i = 0; i < 8; i++)
		{
			cout << setw(29) << col1 << i + 1;
			for (int j = 0; j < 8; j++)
			{
				switch (board[i][j])
				{
				case '@':
					cout << col1 << "  \t" << '@';
					break;
				case '&':
					cout << col2 << "  \t" << '&';
					break;
				case '*':
					cout << col3 << "  \t" << '*';
					break;
				case '%':
					cout << col4 << "  \t" << '%';
					break;
				case '$':
					cout << col5 << "  \t" << '$';
					break;
				}
			}
			cout << endl << endl;
		}
		cout << endl;
		//taking input for candies to swap
		int r1, c1, r2, c2;
		cout << col3 << "FOR 1ST CANDIE\n\tEnter Row : ";
		cin >> r1;
		cout << "\tEnter column : ";
		cin >> c1;
		cout << col5 << "FOR 2ND CANDIE\n\tEnter Row : ";
		cin >> r2;
		cout << "\tEnter column : ";
		cin >> c2;
		clearScreen();
		if (board[r2][c2] == board[r1 - 1][c1] || board[r2][c2] == board[r1 + 1][c1] || board[r2][c2] == board[r1][c1 - 1] || board[r2][c2] == board[r1][c1 + 1])
			swap(board[r1 - 1][c1 - 1], board[r2 - 1][c2 - 1]);
		else
		{
			cout << "\n\n\n" << setw(70) << "Move lost!\n" << setw(85) << "Only consecuitve swapping is allowed.\n";
			this_thread::sleep_for(chrono::seconds(2));
			clearScreen();
		}

		//Function to identify matches and add score
		checkingMatchesScore();

		//Function to generate empty spaces, replace them and generate random entries
		EmptyReplacingRandom();
		if (score >= 70)
			win();
	}
}
//identifying matches and increasing score accordingly
void checkingMatchesScore()
{
	for (int i = 0; i < 8; i++) 
		for (int j = 0; j < 8; j++) 
		{
			// Check horizontally
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]) 
				score += 10;
		}

	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
		{
			// Check vertically
			if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j])
				score += 10;
		}

	// Check diagonally (forward direction)
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
			if (board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2])
				score += 20;

	// Check diagonally (reverse direction)
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
			if (board[i][j] == board[i - 1][j - 1] && board[i][j] == board[i - 2][j - 2])
				score += 20;

	// Check for "L" shape matches in all four orientations
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
		{
			// Check for 1st "L" shape
			if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i + 2][j] == board[i + 2][j + 1] && board[i + 2][j] == board[i + 2][j + 2])
				score += 25;
			// Check for 2nd "L" shape
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i + 1][j + 2] && board[i][j] == board[i + 2][j + 2])
				score += 25;
			// Check for 3rd "L" shape
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j])
				score += 25;
			// Check for 4th "L" shape
			if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 2][j - 1] && board[i][j] == board[i + 2][j - 2])
				score += 25;
		}
}
//function to remove candies when have a match, shifting them on top and creating random entries on top
void EmptyReplacingRandom()
{
	// Remove candies that form a match
	for (int i = 0; i < 8; i++) 
		for (int j = 0; j < 6; j++) 
		{
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2]) 
				board[i][j] = board[i][j + 1] = board[i][j + 2] = ' ';
			else if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j]) 
				board[i][j] = board[i + 1][j] = board[i + 2][j] = ' ';
			else if (board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2]) 
				board[i][j] = board[i + 1][j + 1] = board[i + 2][j + 2] = ' ';
			else if (board[i][j] == board[i - 1][j - 1] && board[i][j] == board[i - 2][j - 2]) 
				board[i][j] = board[i - 1][j - 1] = board[i - 2][j - 2] = ' ';
		}
	// Display the board with empty spaces on specific places
	cout << "\n\n\n";
	for (int i = 0; i < 8; i++)
	{
		cout << setw(30) << "  " << col2 << i + 1 << "  ";
		for (int j = 0; j < 8; j++)
		{
			switch (board[i][j])
			{
			case' ':
				cout << "\t" << ' ';
				break;
			case '@':
				cout << col1 << "\t" << '@';
				break;
			case '&':
				cout << col2 << "\t" << '&';
				break;
			case '*':
				cout << col3 << "\t" << '*';
				break;
			case '%':
				cout << col4 << "\t" << '%';
				break;
			case '$':
				cout << col5 << "\t" << '$';
				break;
			}
		}
		cout << endl << endl;
	}
	//displaying sweet! when candies get matched
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "      Sweet!     ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(2));
	clearScreen();

	//candies taking place of empty spaces
	for (int i = 7; i >= 0; i--)
	{
		for (int j = 7; j >= 0; j--)
		{
			if (board[i + 1][j] == ' ')
			{
				swap(board[i][j], board[i + 1][j]);//horizontal or diagonal
			}
		}
	}
	for (int k = 1; k <= 8; k++)
		for (int i = 0; i < 8; i++)
			for (int j = 0; j < 8; j++)
			{
				if (board[i + 1][j] == ' ')
					swap(board[i][j], board[i + 1][j]);//vertical
			}
	// Display the board with empty spaces on top
	cout << "\n\n\n";
	for (int i = 0; i < 8; i++)
	{
		cout << setw(30) << "  " << col2 << i + 1 << "  ";
		for (int j = 0; j < 8; j++)
		{
			switch (board[i][j])
			{
			case' ':
				cout << "\t" << ' ';
				break;
			case '@':
				cout << col1 << "\t" << '@';
				break;
			case '&':
				cout << col2 << "\t" << '&';
				break;
			case '*':
				cout << col3 << "\t" << '*';
				break;
			case '%':
				cout << col4 << "\t" << '%';
				break;
			case '$':
				cout << col5 << "\t" << '$';
				break;
			}
		}
		cout << endl << endl;
	}
	this_thread::sleep_for(chrono::seconds(1));
	clearScreen();

	// Fill empty spaces with new random candies
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			if (board[i][j] == ' ')
			{
				int entry = rand() % 5;
				switch (entry) {
				case 0:
					board[i][j] = '@';
					break;
				case 1:
					board[i][j] = '&';
					break;
				case 2:
					board[i][j] = '*';
					break;
				case 3:
					board[i][j] = '%';
					break;
				case 4:
					board[i][j] = '$';
					break;
				}
			}
		}
	}
}


                                                               //FUNCTIONS FOR HARD MODE
//when user selects easy mode to play
void case1b()
{
	srand(time(0));
	//function to make board
	makingboardb();
	hardGameController();
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "    No moves!    ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	lose();
}
//forms the board of candies
void makingboardb()
{
	bool gen = 1;
	while (gen == 1)
	{
		bool t = 1;
		int entry;
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				entry = rand() % 7;
				switch (entry)
				{
				case 0:
					board2[i][j] = '@';
					break;
				case 1:
					board2[i][j] = '&';
					break;
				case 2:
					board2[i][j] = '*';
					break;
				case 3:
					board2[i][j] = '%';
					break;
				case 4:
					board2[i][j] = '$';
					break;
				case 5:
					board2[i][j] = '#';
					break;
				case 6:
					board2[i][j] = 'X';
					break;
				}
			}
		}

		//Check for matches if already exist
		for (int i = 0; i < 10; i++)
			for (int j = 0; j < 10; j++)
			{
				if (board2[i][j] == board2[i][j + 1] && board2[i][j] == board2[i][j + 2] || board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j] || board2[i][j] == board2[i + 1][j + 1] && board2[i][j] == board2[i + 2][j + 2] || board2[i][j] == board2[i - 1][j - 1] && board2[i][j] == board2[i - 2][j - 2])
				{
					t = 0;
				}
			}
		if (t == 0)
		{
			gen = 1;
		}
		else
		{
			gen = 0;
		}
	}
}
//keeps updating the board and checking time and moves
void hardGameController()
{
	time_t start_time, current_time;
	double elapsed_time;
	start_time = time(NULL);

	for (int i = 15; i > 0; i--)
	{
		current_time = time(NULL);
		elapsed_time = difftime(current_time, start_time);

		if (elapsed_time >= 40)
		{
			cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
			cout << setw(46) << "|" << col4 << "    Time's up!   ";
			cout << col1 << "|\n" << setw(65) << "-------------------\n";
			this_thread::sleep_for(chrono::seconds(3));
			clearScreen();
			lose();
		}

		cout << "\n";
		cout << col4 << setw(47) << "Score: " << score << "       Target: 125" << "       Moves: " << i << "       Time: " << 40 - elapsed_time << "\n\n";
		cout << setw(39);
		for (int i = 0; i < 10; i++)
			cout << col1 << i + 1 << "\t";
		cout << "\n\n\n\n";
		for (int i = 0; i < 10; i++)
		{
			cout << setw(27) << col1 << i + 1 << "   ";
			for (int j = 0; j < 10; j++)
			{
				switch (board2[i][j])
				{
				case '@':
					cout << col1 << "\t" << '@';
					break;
				case '&':
					cout << col2 << "\t" << '&';
					break;
				case '*':
					cout << col3 << "\t" << '*';
					break;
				case '%':
					cout << col4 << "\t" << '%';
					break;
				case '$':
					cout << col5 << "\t" << '$';
					break;
				case '#':
					cout << col6 << "\t" << '#';
					break;
				case 'X':
					cout << col7 << "\t" << 'X';
					break;
				}
			}
			cout << endl << endl;
		}
		cout << endl;
		//taking input for candies to swap
		int r1, c1, r2, c2;
		cout << col3 << "FOR 1ST CANDIE\n\tEnter Row : ";
		cin >> r1;
		cout << "\tEnter column : ";
		cin >> c1;
		cout << col5 << "FOR 2ND CANDIE\n\tEnter Row : ";
		cin >> r2;
		cout << "\tEnter column : ";
		cin >> c2;
		clearScreen();
		if (board2[r2][c2] == board2[r1 - 1][c1] || board2[r2][c2] == board2[r1 + 1][c1] || board2[r2][c2] == board2[r1][c1 - 1] || board2[r2][c2] == board2[r1][c1 + 1])
			swap(board2[r1 - 1][c1 - 1], board2[r2 - 1][c2 - 1]);
		else
		{
			cout << "\n\n\n" << setw(70) << "Move lost!\n" << setw(85) << "Only consecuitve swapping is allowed.\n";
			this_thread::sleep_for(chrono::seconds(2));
			clearScreen();
		}

		//Function to identify matches and add score
		checkingMatchesScore2();

		//Function to generate empty spaces, replace them and generate random entries
		EmptyReplacingRandom2();
		if (score >= 125)
			win();
	}
}
//checking matches ifd formed and inceasing score accordingly
void checkingMatchesScore2()
{
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++) 
		{
			// Check horizontally
			if (board2[i][j] == board2[i][j + 1] && board2[i][j] == board2[i][j + 2])
				score += 10;
		}

	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
		{
			// Check vertically
			if (board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j])
				score += 10;
		}

	// Check diagonally (forward direction)
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
			if (board2[i][j] == board2[i + 1][j + 1] && board2[i][j] == board2[i + 2][j + 2])
				score += 20;

	// Check diagonally (reverse direction)
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
			if (board2[i][j] == board2[i - 1][j - 1] && board2[i][j] == board2[i - 2][j - 2])
				score += 20;

	// Check for "L" shape matches in all four orientations
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
		{
			// Check for 1st "L" shape 
			if (board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j] && board2[i + 2][j] == board2[i + 2][j + 1] && board2[i + 2][j] == board2[i + 2][j + 2])
				score += 25;

			// Check for 2nd "L" shape
			if (board2[i][j] == board2[i][j + 1] && board2[i][j] == board2[i][j + 2] && board2[i][j] == board2[i + 1][j + 2] && board2[i][j] == board2[i + 2][j + 2])
				score += 25;

			// Check for 3rd "L" shape 
			if (board2[i][j] == board2[i][j + 1] && board2[i][j] == board2[i][j + 2] && board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j])
				score += 25;

			// Check for 4th "L" shape 
			if (board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j] && board2[i][j] == board2[i + 2][j - 1] && board2[i][j] == board2[i + 2][j - 2])
				score += 25;
		}

}
//function to remove candies when have a match, shifting them on top and creating random entries on top
void EmptyReplacingRandom2()
{
	// Remove candies that form a match and replace them with empty spaces
	for (int i = 0; i < 10; i++) 
		for (int j = 0; j < 10; j++) 
		{
			if (board2[i][j] == board2[i][j + 1] && board2[i][j] == board2[i][j + 2]) 
				board2[i][j] = board2[i][j + 1] = board2[i][j + 2] = ' ';
			else if (board2[i][j] == board2[i + 1][j] && board2[i][j] == board2[i + 2][j]) 
				board2[i][j] = board2[i + 1][j] = board2[i + 2][j] = ' ';
			else if (board2[i][j] == board2[i + 1][j + 1] && board2[i][j] == board2[i + 2][j + 2]) 
				board2[i][j] = board2[i + 1][j + 1] = board2[i + 2][j + 2] = ' ';
			else if (board2[i][j] == board2[i - 1][j - 1] && board2[i][j] == board2[i - 2][j - 2]) 
				board2[i][j] = board2[i - 1][j - 1] = board2[i - 2][j - 2] = ' ';
		}
	// Display the board with empty spaces on specific places
	cout << "\n\n\n";
	for (int i = 0; i < 10; i++)
	{
		cout << setw(30) << "  " << col2 << i + 1 << "  ";
		for (int j = 0; j < 10; j++)
		{
			switch (board2[i][j])
			{
			case' ':
				cout << "\t" << ' ';
				break;
			case '@':
				cout << col1 << "\t" << '@';
				break;
			case '&':
				cout << col2 << "\t" << '&';
				break;
			case '*':
				cout << col3 << "\t" << '*';
				break;
			case '%':
				cout << col4 << "\t" << '%';
				break;
			case '$':
				cout << col5 << "\t" << '$';
				break;
			case '#':
				cout << col6 << "\t" << '#';
				break;
			case 'X':
				cout << col7 << "\t" << 'X';
				break;
			}
		}
		cout << endl << endl;
	}
	//displaying sweet! when candies get matched
	cout << "\n\n\n" << col1 << setw(65) << "-------------------\n";
	cout << setw(46) << "|" << col4 << "      Sweet!     ";
	cout << col1 << "|\n" << setw(65) << "-------------------\n";
	this_thread::sleep_for(chrono::seconds(2));
	clearScreen();

	//candies taking place of empty spaces
	for (int i = 9; i >= 0; i--)
		for (int j = 9; j >= 0; j--)
		{
			if (board2[i + 1][j] == ' ')
				swap(board2[i][j], board2[i + 1][j]);//horizontal or diagonal
		}
	for (int k = 1; k <= 10; k++)
		for (int i = 0; i < 10; i++)
			for (int j = 0; j < 10; j++)
				if (board2[i + 1][j] == ' ')
					swap(board2[i][j], board2[i + 1][j]);//vertical
	// Display the board with empty spaces on top
	cout << "\n\n\n";
	for (int i = 0; i < 10; i++)
	{
		cout << setw(30) << "  " << col2 << i + 1 << "  ";
		for (int j = 0; j < 10; j++)
		{
			switch (board2[i][j])
			{
			case' ':
				cout << "\t" << ' ';
				break;
			case '@':
				cout << col1 << "\t" << '@';
				break;
			case '&':
				cout << col2 << "\t" << '&';
				break;
			case '*':
				cout << col3 << "\t" << '*';
				break;
			case '%':
				cout << col4 << "\t" << '%';
				break;
			case '$':
				cout << col5 << "\t" << '$';
				break;
			case '#':
				cout << col6 << "\t" << '#';
				break;
			case 'X':
				cout << col7 << "\t" << 'X';
				break;
			}
		}
		cout << endl << endl;
	}
	this_thread::sleep_for(chrono::seconds(1));
	clearScreen();

	// Fill empty spaces with new random candies
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
			if (board2[i][j] == ' ')
			{
				int entry = rand() % 7;
				switch (entry) 
				{
				case 0:
					board2[i][j] = '@';
					break;
				case 1:
					board2[i][j] = '&';
					break;
				case 2:
					board2[i][j] = '*';
					break;
				case 3:
					board2[i][j] = '%';
					break;
				case 4:
					board2[i][j] = '$';
					break;
				case 5:
					board2[i][j] = '#';
					break;
				case 6:
					board2[i][j] = 'X';
					break;
				}
			}
}
