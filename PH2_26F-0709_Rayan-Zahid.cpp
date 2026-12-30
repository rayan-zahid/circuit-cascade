//============================================
//		CIRCUIT CASCADE 
//	 PF LAB SEMESTER PROJECT
//		    PHASE 2
// Members:
// Muhammad Rayan Zahid | 26F-0709 | BCS-1B
// Kashifa Arif			| 26F-0573 | BCS-1B
//============================================
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<cstring>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;

// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
//  Paste this above main(). Do not change the values.
// ============================================================================

// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64

// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                 // T-junction
const int CROSS = 3;
const int SOURCE = 4;                 // fixed
const int BATTERY = 5;                 // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true  },   // CROSS
	{ true,  true,  true,  true  },   // SOURCE
	{ true,  true,  true,  true  }    // BATTERY
};

// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

// ---------- Rules ----------
const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
const int START_TRIES = 500;        // attempts to build a start board with no circuit

// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;              // 20 characters + '\0'

// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V2
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2I1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
	{ // V3
		"L3T3L3L3I1L3B0L1",
		"I3X3T1X3L1I2I0X3",
		"I3X3L0I1L3I1I0L3",
		"S0I1I1I0I1I1T2T3",
		"I3T1T3L0L1T2I0X1",
		"I1L0T3L2T0I1I0I0",
		"I1L2L1T0I2I3I0X1",
		"T1T1I0T3L2I0B0L1" },
	{ // V4
		"T0L3T0I3L2T1I3B0",
		"L2I3I2L3L2L1T2T2",
		"I3X1L3I0L1I2T2X1",
		"L3L3I2L1I3L0I3L0",
		"S0I1L1T1I0L1I2L3",
		"L1T2I0I2L2I1X1L2",
		"L3I1L3L2L0L3L1L3",
		"T1X2T3T3I1L3L1L2" }
};

int main() {
	srand((unsigned)time(0));
	char name[NAME_SIZE]={'\0'}, line[LINE_SIZE] = {'\0'};
	bool powered[ROWS][COLS] = { false };
	char hsName[MAX_SCORES][NAME_SIZE] = { '\0' };
	int hsScore[MAX_SCORES] = { 0 };
	int hsLevel[MAX_SCORES] = { 0 };
	int count = 0;
	int boardNo = (DEV_TEST + 3) % 4;
	//game name and header

	cout << setfill('=') << setw(62) << '=' << endl;
	cout << "\033[93m   C I R C U I T   C A S C A D E\033[0m\n";
	cout << "   Connect the source to the batteries. Trigger cascades.\n";
	cout << setw(62) << '=';
	cout << setfill(' ');

	//	|=============================|
	//	| M1 Name and Menus (D1)	  |
	//	|=============================|
	bool valid = false;

	while (!valid) {
		cout << "\nEnter your name: ";
		if (!cin.getline(line, LINE_SIZE))
			return 0;

		//DUPLICATE 1 OF 3 removing spaces from both end 
		while (line[0] == ' ') {
			for (int i = 0;i < (int)strlen(line);i++) {
				line[i] = line[i + 1];
			}
		}
		int i = (int)strlen(line) - 1;
		while (i >= 0 && line[i] == ' ') {
			line[i] = '\0';
			i--;
		}


		bool ok = true;
		int letters = 0, lineLength = (int)strlen(line);

		//letters checking
		for (int i = 0;i < lineLength;i++) {
			if ((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z'))
				letters++;
			else if (line[i] != ' ' && (line[i] < '0' || line[i]> '9'))
				ok = false;
		}

		//checking all rules and displaying message accordingly
		if (lineLength >= 1 && lineLength <= 20 && ok && letters >= 1) {
			strcpy(name, line);
			cout << "Welcome, " << name << "!\n";
			valid = true;
		}
		else {
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.";
		}
	}

	//menu dipslay
	int menu = 1;

	while (menu > 0) {
		int choice = 0;
		if (menu == 1) {
			//main menu
			cout << "\nMAIN MENU\n";
			cout << "  1  Play a level\n  2  How to Play\n";
			cout << "  3  High Scores\n  0  Exit";
		}
		else {
			//level menu
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0;i < LEVELS;i++) {
				cout << ' '<<i+1<<' ';
				cout << left << setw(14) << LEVEL_NAME[i];
				cout << left << setw(5) << "moves" << right << setw(3) << LEVEL_MOVES[i];
				cout << setw(8) << "target" << right << setw(5) << LEVEL_TARGET[i];
				cout << setw(9) << "hints " << LEVEL_HINTS[i];
				cout << '\n';
			}
			cout << " 0 Back";
		}
		valid = false;
		while (!valid) {
			choice = 0;
			cout << "\nChoice: ";
			if (!cin.getline(line, LINE_SIZE))
				return 0;
			//DUPLICATE 2 OF 3 removing spaces from both end 
			while (line[0] == ' ') {
				for (int i = 0;i < (int)strlen(line);i++) {
					line[i] = line[i + 1];
				}
			}
			int i = (int)strlen(line) - 1;
			while (i >= 0 && line[i] == ' ') {
				line[i] = '\0';
				i--;
			}

			//checking whether the user entered digits only
			bool digitsOnly = true;
			int lineLength = (int)strlen(line);
			if (lineLength == 0)
				digitsOnly = false;

			for (int i = 0;i < lineLength;i++) {
				if (line[i] < '0' || line[i]>'9')
					digitsOnly = false;
			}

			if (!digitsOnly)
				//displaying message if only digits not entered
				cout << "\nPlease type a number.";
			else {
				//setting choice to the number in line
				for (int i = 0;i < lineLength;i++) {
					if (choice <= 99)
						choice = choice * 10 + (line[i] - '0');
				}
				//checking whether the number lie in range or not
				if (choice > 3 || choice < 0)
					cout << "\nPlease choose a number from 0 to 3.";
				else
					valid = true;
			}
		}

		//displaying menu according to the user choice
		if (menu == 1) {
			if (choice == 0)
				menu = 0;
			else if (choice == 1)
				menu = 2;
			else if (choice == 2) {
				cout << "\nHOW TO PLAY\n";
				cout << "  The board is an 8 x 8 grid of wire tiles. Energy leaves the source S and\n  flows along wires.Two tiles connect only when both have an arm on the shared side.\n  Rotate or swap tiles to build a path from S to a battery B.\n";
				cout << "\n  When a battery is powered you complete a CIRCUIT:\n";
				cout << "    - every powered wire tile is removed and replaced by a new random tile;\n    - points = tiles x 10 x stage multiplier + 100 for each powered battery;\n    - if the new tiles form another circuit, it is a CASCADE : the next stage\n   scores again with a bigger multiplier(x2, then x3 at most), up to 10 stages.\n";
				cout << "\n  Each rotate or swap uses one move. Hints and help are free.\n  Reach the target score before your moves run out to win the level.\n  Moves you have left give a bonus of 10 points each.\n";
				cout << "\nCOMMANDS (capital or small letters both work)\n";
				cout << left << setw(25) << "  R row col";
				cout << "Rotate a tile a quarter turn clockwise.   Example: R 4 2\n";
				cout << left << setw(25) << "  S row col dir";
				cout << "Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R\n";
				cout << left << setw(25) << "  H";
				cout << "Hint: suggests a good move (limited, does not use a move)\n";
				cout << left << setw(25) << "  HELP";
				cout << "Show this list\n";
				cout << left << setw(25) << "  Q";
				cout << "Quit the level (asks to confirm)\n";
				cout << "\nSYMBOLS\n";
				cout << "  S = source (energy starts here)     B = battery (connect it to score)\n  | and - = straight wire   + = corner, T-junction or cross   * = powered wire\n  Yellow = powered.  White = connected, no power.\n  Two tiles connect only when BOTH have an arm on the side they share.\n";


				menu = 1;
			}
			else {
				if (count == 0) {
					cout << "\n\033[93mNo levels completed yet.\033[0m\n";
				}
				else {
					cout << "\nHIGH SCORES\n";
					for (int i = 0;i < count;i++) {
						cout << setw(3) << i + 1 << "  " << left << setw(22) << hsName[i] << right << setw(6) << hsScore[i] << "  Level " << hsLevel[i] << '\n';
					}
				}
				menu = 1;
			}
		}
		else {
			if (choice == 0)
				menu = 1;
			else {
				//	|========================================|
				//	| M2 Start a level and Draw it (D2 & D3) |
				//	|========================================|
				int levelIndex = choice - 1;
				int movesLeft = LEVEL_MOVES[levelIndex];
				int target = LEVEL_TARGET[levelIndex];
				int hintsLeft = LEVEL_HINTS[levelIndex];
				int type[ROWS][COLS] = { 0 }, rotation[ROWS][COLS] = { 0 };
				int tries = 0;
				int score = 0;
				bool hasCircuit = true;
				int poweredTiles = 0;
				int poweredBatteries = 0;
				int stage = 0, bestStage = 0, cascades = 0, multiplier = 1;
				int points = 0, bonus = 0;
				//generating random board (max. 500 tries)
				while (tries < START_TRIES && hasCircuit) {
					tries++;
					for (int r = 0;r < ROWS;r++) {
						for (int c = 0;c < COLS;c++) {
							//DEV_TEST code (change DEV_TEST from 0 to 1,2,3 to run this)
							if (DEV_TEST != 0) {
								char code = TEST_BOARD[boardNo][r][2 * c];
								for (int k = 0;k < TILE_TYPES;k++) {
									if (TILE_CODE[k] == code)
									type[r][c] = k;
								}
								rotation[r][c] = TEST_BOARD[boardNo][r][2 * c + 1] - '0';
							}
							//when dev_test is 0
							else if (LEVEL_LAYOUT[levelIndex][r][c] == 'S') {
								type[r][c] = SOURCE;
								rotation[r][c] = 0;
							}
							else if (LEVEL_LAYOUT[levelIndex][r][c] == 'B') {
								type[r][c] = BATTERY;
								rotation[r][c] = 0;
							}
							else {
								//DUPLICATE 1 of 2 Random tile code
								int pick = rand() % 100;
								if (pick < 30)
									type[r][c] = STRAIGHT;
								else if (pick < 65)
									type[r][c] = CORNER;
								else if (pick < 90)
									type[r][c] = TEE;
								else
									type[r][c] = CROSS;
								rotation[r][c] = rand() % 4;
							}
						}
					}


					//	|========================================|
					//	| M3 The network (D5)                    |
					//	|========================================|

				   // DUPLICATE 1 of 5: network search
					int sr = 0, sc = 0;
					for (int r = 0;r < ROWS;r++) {
						for (int c = 0;c < COLS;c++) {
							powered[r][c] = false;
							if (type[r][c] == SOURCE) {
								sr = r;
								sc = c;
							}
						}
					}

					//the queue: queueRow/queueCol hold the cells, head = front, tail = next free place
					int queueRow[CELLS], queueCol[CELLS];
					int head = 0, tail = 0;
					powered[sr][sc] = true;
					queueRow[tail] = sr;
					queueCol[tail] = sc;
					tail++;

					while (head < tail) {
						int r = queueRow[head];
						int c = queueCol[head];
						head++;
						int t = type[r][c];
						int rot = rotation[r][c];

						for (int d = 0;d < DIRS;d++) {
							int r2 = r, c2 = c;
							if (d == 0)
								r2 = r - 1;
							if (d == 1)
								c2 = c + 1;
							if (d == 2)
								r2 = r + 1;
							if (d == 3)
								c2 = c - 1;

							if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS) {
								if (!powered[r2][c2]) {
									int back = (d + 2) % 4;
									int t2 = type[r2][c2];
									int rot2 = rotation[r2][c2];
									bool open1 = BASE_OPEN[t][(d - rot + 4) % 4];
									bool open2 = BASE_OPEN[t2][(back - rot2 + 4) % 4];
									if (open1 && open2) {
										powered[r2][c2] = true;
										queueRow[tail] = r2;
										queueCol[tail] = c2;
										tail++;
									}
								}
							}
						}
					}

					poweredTiles = 0;
					poweredBatteries = 0;
					for (int r = 0;r < ROWS;r++) {
						for (int c = 0;c < COLS;c++) {
							if (powered[r][c]) {
								if (type[r][c] == BATTERY)
									poweredBatteries++;
								else if (type[r][c] != SOURCE)
									poweredTiles++;
							}
						}
					}
					if (poweredBatteries > 0 && DEV_TEST == 0)
						hasCircuit = true;
					else
						hasCircuit = false;
				}

				//|========================================|
				//| M4 Checking Commands (D4)              |
				//|========================================|

				bool levelOver = false;
				char message[LINE_SIZE] = "OK. Build a path from S to a Battery B";

				while (!levelOver) {

					// DUPLICATE 2 of 5: network search
					int sr = 0, sc = 0;
					for (int r = 0;r < ROWS;r++) {
						for (int c = 0;c < COLS;c++) {
							powered[r][c] = false;
							if (type[r][c] == SOURCE) {
								sr = r;
								sc = c;
							}
						}
					}

					//the queue: queueRow/queueCol hold the cells, head = front, tail = next free place
					int queueRow[CELLS], queueCol[CELLS];
					int head = 0, tail = 0;
					powered[sr][sc] = true;
					queueRow[tail] = sr;
					queueCol[tail] = sc;
					tail++;

					while (head < tail) {
						int r = queueRow[head];
						int c = queueCol[head];
						head++;
						int t = type[r][c];
						int rot = rotation[r][c];

						for (int d = 0;d < DIRS;d++) {
							int r2 = r, c2 = c;
							if (d == 0)
								r2 = r - 1;
							if (d == 1)
								c2 = c + 1;
							if (d == 2)
								r2 = r + 1;
							if (d == 3)
								c2 = c - 1;

							if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS) {
								if (!powered[r2][c2]) {
									int back = (d + 2) % 4;
									int t2 = type[r2][c2];
									int rot2 = rotation[r2][c2];
									bool open1 = BASE_OPEN[t][(d - rot + 4) % 4];
									bool open2 = BASE_OPEN[t2][(back - rot2 + 4) % 4];
									if (open1 && open2) {
										powered[r2][c2] = true;
										queueRow[tail] = r2;
										queueCol[tail] = c2;
										tail++;
									}
								}
							}
						}
					}

					poweredTiles = 0;
					poweredBatteries = 0;
					for (int r = 0;r < ROWS;r++) {
						for (int c = 0;c < COLS;c++) {
							if (powered[r][c]) {
								if (type[r][c] == BATTERY)
									poweredBatteries++;
								else if (type[r][c] != SOURCE)
									poweredTiles++;
							}
						}
					}


					//level header
					cout << setfill('=') << setw(62) << '=' << endl;
					cout << setfill(' ');
					cout << "\033[97m LEVEL " << levelIndex + 1 << ": " << setw(10) << LEVEL_NAME[levelIndex] << "\033[0m";
					cout << setw(15) << "Player: " << name << endl;
					if (movesLeft <= 5)
						cout << " Moves left: \033[91m" << movesLeft << "/" << LEVEL_MOVES[levelIndex] << "\033[0m";
					else
						cout << " Moves left: \033[97m" << movesLeft << "/" << LEVEL_MOVES[levelIndex] << "\033[0m";
					cout << setw(11) << "Score: " << "\033[93m" << setw(4) << score << "/" << setw(4) << target << "\033[0m";
					cout << setw(10) << "Hints: " << hintsLeft;
					cout << endl;
					cout << setfill('=') << setw(62) << '=' << endl << endl << setfill(' ');
					cout << "\033[96m" << setw(7) << "1" << setw(5) << "2" << setw(5) << "3" << setw(5) << "4" << setw(5) << "5" << setw(5) << "6" << setw(5) << "7" << setw(5) << "8" << "\033[0m" << endl;

					//printing board
					int t = 0, rot = 0;
					bool openUp, openRight, openDown, openLeft;
					for (int r = 0;r < ROWS;r++) {
						for (int k = 1;k <= 3;k++) {
							if (k == 2)
								cout << "\033[96m " << r + 1 << "  \033[0m";
							else
								cout << "    ";
							for (int c = 0;c < COLS;c++) {
								t = type[r][c];
								rot = rotation[r][c];
								openUp = BASE_OPEN[t][(0 - rot + 4) % 4];
								openRight = BASE_OPEN[t][(1 - rot + 4) % 4];
								openDown = BASE_OPEN[t][(2 - rot + 4) % 4];
								openLeft = BASE_OPEN[t][(3 - rot + 4) % 4];

								if (k == 2) {
									if (openLeft) {
										if (powered[r][c])
											cout << "\033[1;93m--\033[0m";
										else
											cout << "--";
									}
									else
										cout << "  ";

									if (t == SOURCE)
										cout << "\033[37;45mS\033[0m";
									else if (t == BATTERY)
										cout << "\033[37;46mB\033[0m";
									else if (powered[r][c])
										cout << "\033[1;93m*\033[0m";
									else if (t == STRAIGHT && openUp) {
										if (powered[r][c])
											cout << "\033[1;93m|\033[0m";
										else
											cout << "|";
									}
									else if (t == STRAIGHT)
										cout << "-";
									else
										cout << "+";

									if (openRight) {
										if (powered[r][c])
											cout << "\033[1;93m--\033[0m";
										else
											cout << "--";
									}
									else
										cout << "  ";
								}
								else {
									if ((k == 1 && openUp) || (k == 3 && openDown)) {
										if (powered[r][c])
											cout << "\033[1;93m  |  \033[0m";
										else
											cout << "  |  ";
									}
									else
										cout << "     ";
								}


							}

							if (k == 2)
								cout << "\033[96m " << r + 1 << "\033[0m";
							cout << endl;
						}

					}
					//botom line
					cout << "\033[96m" << setw(7) << "1" << setw(5) << "2" << setw(5) << "3" << setw(5) << "4" << setw(5) << "5" << setw(5) << "6" << setw(5) << "7" << setw(5) << "8" << "\033[0m" << endl;
					cout << endl << "\033[97m" << message << "\033[0m" << endl;
					cout << "Commands: R row col | S row col U/D/L/R | H = Hint | HELP | Q = Quit" << endl;
					message[0] = '\0';

					//reading command
					bool moveUsed = false;
					cout << "> ";
					if (!cin.getline(line, LINE_SIZE))
						return 0;

					//DUPLICATE 3 OF 3 removing spaces from both end 
					while (line[0] == ' ') {
						for (int i = 0;i < (int)strlen(line);i++) {
							line[i] = line[i + 1];
						}
					}
					int i = (int)strlen(line) - 1;
					while (i >= 0 && line[i] == ' ') {
						line[i] = '\0';
						i--;
					}

					//splitting the line into upper case words
					char word[MAX_TOKENS][TOKEN_SIZE];
					int n = 0;
					int pos = 0, len = (int)strlen(line);
					while (pos < len) {
						while (pos < len && line[pos] == ' ')
							pos++;
						if (pos < len) {
							int k = 0;
							while (pos < len && line[pos] != ' ') {
								if (n < MAX_TOKENS && k < TOKEN_SIZE - 1) {
									char ch = line[pos];
									if (ch >= 'a' && ch <= 'z')
										ch = (char)(ch - 'a' + 'A');
									word[n][k] = ch;
									k++;
								}
								pos++;
							}
							if (n < MAX_TOKENS)
								word[n][k] = '\0';
							n++;
						}
					}

					if (n == 0) {
						strcpy(message, "Type a command. HELP shows the list.");
					}
					else if (strcmp(word[0], "R") == 0 || strcmp(word[0], "ROTATE") == 0) {
						bool allNumbers = true;
						int num[2] = { 0, 0 };
						if (n == 3) {
							for (int w = 0;w < 2;w++) {
								for (int k = 0;word[w + 1][k] != '\0';k++) {
									if (word[w + 1][k] < '0' || word[w + 1][k] > '9')
										allNumbers = false;
									else if (num[w] <= 99)
										num[w] = num[w] * 10 + (word[w + 1][k] - '0');
								}
							}
						}
						if (n != 3 || !allNumbers) {
							strcpy(message, "Usage: R row col");
						}
						else if (num[0] < 1 || num[0] > ROWS || num[1] < 1 || num[1] > COLS) {
							strcpy(message, "Row and column must be 1 to 8.");
						}
						else {
							int r = num[0] - 1, c = num[1] - 1;
							if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
								strcpy(message, "That tile is fixed and cannot be rotated.");
							}
							else if (type[r][c] == CROSS) {
								strcpy(message, "A cross looks the same in every direction. Rotating it does nothing.");
							}
							else {
								rotation[r][c] = (rotation[r][c] + 1) % 4;
								strcpy(message, "OK. Rotated the tile at row ");
								strcat(message, word[1]);
								strcat(message, ", column ");
								strcat(message, word[2]);
								strcat(message, ".");
								moveUsed = true;
							}
						}
					}

					else if (strcmp(word[0], "S") == 0 || strcmp(word[0], "SWAP") == 0) {
						bool allNumbers = true;
						int num[2] = { 0, 0 };
						bool validDir = false;
						if (n == 4) {
							for (int w = 0;w < 2;w++) {
								for (int k = 0;word[w + 1][k] != '\0';k++) {
									if (word[w + 1][k] < '0' || word[w + 1][k] > '9')
										allNumbers = false;
									else if (num[w] <= 99)
										num[w] = num[w] * 10 + (word[w + 1][k] - '0');
								}
							}
							if (strcmp(word[3], "U") == 0 || strcmp(word[3], "UP") == 0
								|| strcmp(word[3], "R") == 0 || strcmp(word[3], "RIGHT") == 0
								|| strcmp(word[3], "D") == 0 || strcmp(word[3], "DOWN") == 0
								|| strcmp(word[3], "L") == 0 || strcmp(word[3], "LEFT") == 0)
								validDir = true;
						}
						if (n != 4 || !allNumbers || !validDir) {
							strcpy(message, "Usage: S row col U/D/L/R");
						}
						else {
							int r1 = num[0], c1 = num[1];
							int r2 = r1, c2 = c1;
							char dir = word[3][0];
							if (dir == 'U')
								r2 = r1 - 1;
							if (dir == 'D')
								r2 = r1 + 1;
							if (dir == 'L')
								c2 = c1 - 1;
							if (dir == 'R')
								c2 = c1 + 1;

							if (r1 < 1 || r1 > ROWS || c1 < 1 || c1 > COLS || r2 < 1 || r2 > ROWS || c2 < 1 || c2 > COLS) {
								strcpy(message, "Both tiles must be on the board.");
							}
							else {
								r1--;c1--;r2--;c2--;
								int t1 = type[r1][c1], t2 = type[r2][c2];
								if (t1 == SOURCE || t1 == BATTERY || t2 == SOURCE || t2 == BATTERY) {
									strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
								}
								else {
									bool same = true;
									for (int d = 0;d < DIRS;d++) {
										if (BASE_OPEN[t1][(d - rotation[r1][c1] + 4) % 4] != BASE_OPEN[t2][(d - rotation[r2][c2] + 4) % 4])
											same = false;
									}
									if (same) {
										strcpy(message, "The two tiles are identical. Swapping them changes nothing.");
									}
									else {
										int tempRot = rotation[r1][c1];
										type[r1][c1] = t2;
										type[r2][c2] = t1;
										rotation[r1][c1] = rotation[r2][c2];
										rotation[r2][c2] = tempRot;
										strcpy(message, "OK. Swapped the two tiles.");
										moveUsed = true;
									}
								}
							}
						}
					}
					else if (strcmp(word[0], "H") == 0 || strcmp(word[0], "HINT") == 0) {

						//|========================================|
						//| M7 Hints and finishing (D7)            |
						//|========================================|
						if (hintsLeft == 0) {
							strcpy(message, "No hints left in this level.");
						}
						else {
							hintsLeft--;
							int bestTiles = poweredTiles;
							int bestKind = -1, bestRow = 0, bestCol = 0;
							bool circuit = false;

							int savedType[ROWS][COLS], savedRot[ROWS][COLS];
							bool savedPowered[ROWS][COLS];
							int savedTiles = poweredTiles, savedBatteries = poweredBatteries;
							for (int r = 0;r < ROWS;r++) {
								for (int c = 0;c < COLS;c++) {
									savedType[r][c] = type[r][c];
									savedRot[r][c] = rotation[r][c];
									savedPowered[r][c] = powered[r][c];
								}
							}
							for (int hr = 0;hr < ROWS && !circuit;hr++) {
								for (int hc = 0;hc < COLS && !circuit;hc++) {
									for (int m = 0;m < 3 && !circuit;m++) {

										//is the move legal (rules of D4)? if yes, do it on the board
										bool legal = false;
										if (m == 0) {
											if (type[hr][hc] != SOURCE && type[hr][hc] != BATTERY && type[hr][hc] != CROSS) {
												rotation[hr][hc] = (rotation[hr][hc] + 1) % 4;
												legal = true;
											}
										}
										else {
											int hr2 = hr, hc2 = hc;
											if (m == 1)
												hc2 = hc + 1;
											else
												hr2 = hr + 1;
											if (hr2 < ROWS && hc2 < COLS) {
												int t1 = type[hr][hc], t2 = type[hr2][hc2];
												if (t1 != SOURCE && t1 != BATTERY && t2 != SOURCE && t2 != BATTERY) {
													bool same = true;
													for (int d = 0;d < DIRS;d++) {
														if (BASE_OPEN[t1][(d - rotation[hr][hc] + 4) % 4] != BASE_OPEN[t2][(d - rotation[hr2][hc2] + 4) % 4])
															same = false;
													}
													if (!same) {
														int tempRot = rotation[hr][hc];
														type[hr][hc] = t2;
														type[hr2][hc2] = t1;
														rotation[hr][hc] = rotation[hr2][hc2];
														rotation[hr2][hc2] = tempRot;
														legal = true;
													}
												}
											}
										}

										if (legal) {
											// DUPLICATE 5 of 5: network search
											int sr = 0, sc = 0;
											for (int r = 0;r < ROWS;r++) {
												for (int c = 0;c < COLS;c++) {
													powered[r][c] = false;
													if (type[r][c] == SOURCE) {
														sr = r;
														sc = c;
													}
												}
											}
											int queueRow[CELLS], queueCol[CELLS];
											int head = 0, tail = 0;
											powered[sr][sc] = true;
											queueRow[tail] = sr;
											queueCol[tail] = sc;
											tail++;
											while (head < tail) {
												int r = queueRow[head];
												int c = queueCol[head];
												head++;
												int t = type[r][c];
												int rot = rotation[r][c];
												for (int d = 0;d < DIRS;d++) {
													int r2 = r, c2 = c;
													if (d == 0)
														r2 = r - 1;
													if (d == 1)
														c2 = c + 1;
													if (d == 2)
														r2 = r + 1;
													if (d == 3)
														c2 = c - 1;
													if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS) {
														if (!powered[r2][c2]) {
															int back = (d + 2) % 4;
															int t2 = type[r2][c2];
															int rot2 = rotation[r2][c2];
															bool open1 = BASE_OPEN[t][(d - rot + 4) % 4];
															bool open2 = BASE_OPEN[t2][(back - rot2 + 4) % 4];
															if (open1 && open2) {
																powered[r2][c2] = true;
																queueRow[tail] = r2;
																queueCol[tail] = c2;
																tail++;
															}
														}
													}
												}
											}
											poweredTiles = 0;
											poweredBatteries = 0;
											for (int r = 0;r < ROWS;r++) {
												for (int c = 0;c < COLS;c++) {
													if (powered[r][c]) {
														if (type[r][c] == BATTERY)
															poweredBatteries++;
														else if (type[r][c] != SOURCE)
															poweredTiles++;
													}
												}
											}

											if (poweredBatteries >= 1) {
												circuit = true;
												bestKind = m;
												bestRow = hr;
												bestCol = hc;
											}
											else if (poweredTiles > bestTiles) {
												bestTiles = poweredTiles;
												bestKind = m;
												bestRow = hr;
												bestCol = hc;
											}

											//put back the saved copy
											for (int r = 0;r < ROWS;r++) {
												for (int c = 0;c < COLS;c++) {
													type[r][c] = savedType[r][c];
													rotation[r][c] = savedRot[r][c];
												}
											}
										}
									}
								}
							}

							//the board is back as it was, so put back the powered flags and the counts too
							for (int r = 0;r < ROWS;r++) {
								for (int c = 0;c < COLS;c++)
									powered[r][c] = savedPowered[r][c];
							}
							poweredTiles = savedTiles;
							poweredBatteries = savedBatteries;

							//the message
							if (bestKind == -1) {
								strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
							}
							else {
								strcpy(message, "Hint: ");
								if (bestKind == 0)
									strcat(message, "R ");
								else
									strcat(message, "S ");
								char text[8];
								text[0] = (char)('1' + bestRow);
								text[1] = ' ';
								text[2] = (char)('1' + bestCol);
								text[3] = '\0';
								strcat(message, text);
								if (bestKind == 1)
									strcat(message, " R");
								if (bestKind == 2)
									strcat(message, " D");
								if (circuit) {
									strcat(message, " completes a circuit.");
								}
								else {
									char num[3];
									int k = 0;
									if (bestTiles >= 10)
										num[k++] = (char)('0' + bestTiles / 10);
									num[k++] = (char)('0' + bestTiles % 10);
									num[k] = '\0';
									strcat(message, " grows the powered network to ");
									strcat(message, num);
									strcat(message, " tiles.");
								}


							}

						}
					}
					else if (strcmp(word[0], "HELP") == 0) {
						cout << "\nCommands:\n";
						cout << "  R row col         rotate a tile\n";
						cout << "  S row col U/D/L/R swap a tile with its neighbour\n";
						cout << "  H                 hint\n";
						cout << "  HELP              this list\n";
						cout << "  Q                 quit the level\n";
					}
					else if (strcmp(word[0], "Q") == 0 || strcmp(word[0], "QUIT") == 0) {
						cout << "Quit this level? Your score will not be saved. (Y/N): ";
						if (!cin.getline(line, LINE_SIZE))
							return 0;
						for (int k = 0;line[k] != '\0';k++) {
							if (line[k] >= 'a' && line[k] <= 'z')
								line[k] = (char)(line[k] - 'a' + 'A');
						}
						if (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0)
							levelOver = true;
						else
							strcpy(message, "OK. Back to the game.");
					}
					else {
						strcpy(message, "Unknown command. Type HELP for the list.");
					}

					//only an accepted move uses a move
					if (moveUsed) {
						movesLeft--;
						stage = 0;
						//|========================================|
						//| M5 Circuits and Cascades (D6)          |
						//|========================================|

						// DUPLICATE 3 of 5: network search
						int sr = 0, sc = 0;
						for (int r = 0;r < ROWS;r++) {
							for (int c = 0;c < COLS;c++) {
								powered[r][c] = false;
								if (type[r][c] == SOURCE) {
									sr = r;
									sc = c;
								}
							}
						}

						//the queue: queueRow/queueCol hold the cells, head = front, tail = next free place
						int queueRow[CELLS], queueCol[CELLS];
						int head = 0, tail = 0;
						powered[sr][sc] = true;
						queueRow[tail] = sr;
						queueCol[tail] = sc;
						tail++;

						while (head < tail) {
							int r = queueRow[head];
							int c = queueCol[head];
							head++;
							int t = type[r][c];
							int rot = rotation[r][c];

							for (int d = 0;d < DIRS;d++) {
								int r2 = r, c2 = c;
								if (d == 0)
									r2 = r - 1;
								if (d == 1)
									c2 = c + 1;
								if (d == 2)
									r2 = r + 1;
								if (d == 3)
									c2 = c - 1;

								if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS) {
									if (!powered[r2][c2]) {
										int back = (d + 2) % 4;
										int t2 = type[r2][c2];
										int rot2 = rotation[r2][c2];
										bool open1 = BASE_OPEN[t][(d - rot + 4) % 4];
										bool open2 = BASE_OPEN[t2][(back - rot2 + 4) % 4];
										if (open1 && open2) {
											powered[r2][c2] = true;
											queueRow[tail] = r2;
											queueCol[tail] = c2;
											tail++;
										}
									}
								}
							}
						}

						poweredTiles = 0;
						poweredBatteries = 0;
						for (int r = 0;r < ROWS;r++) {
							for (int c = 0;c < COLS;c++) {
								if (powered[r][c]) {
									if (type[r][c] == BATTERY)
										poweredBatteries++;
									else if (type[r][c] != SOURCE)
										poweredTiles++;
								}
							}
						}

						while (poweredBatteries > 0 && stage < MAX_STAGES) {
							stage++;
							multiplier = stage;

							if (multiplier > MAX_MULTIPLIER)
								multiplier = MAX_MULTIPLIER;

							points = poweredTiles * POINTS_PER_TILE * multiplier + poweredBatteries * POINTS_BATTERY;
							score += points;

							cout << "\n\033[92mStage " << stage << ": " << poweredTiles << " tiles, " << poweredBatteries << " batteries, " << points << " points\033[0m\n";

							for (int r = 0;r < ROWS;r++) {
								for (int c = 0;c < COLS;c++) {
									if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY) {
										//DUPLICATE 2 of 2 Random tile code
										int pick = rand() % 100;
										if (pick < 30)
											type[r][c] = STRAIGHT;
										else if (pick < 65)
											type[r][c] = CORNER;
										else if (pick < 90)
											type[r][c] = TEE;
										else
											type[r][c] = CROSS;
										rotation[r][c] = rand() % 4;
									}
								}
							}

							// DUPLICATE 4 of 5: network search
							int sr = 0, sc = 0;
							for (int r = 0;r < ROWS;r++) {
								for (int c = 0;c < COLS;c++) {
									powered[r][c] = false;
									if (type[r][c] == SOURCE) {
										sr = r;
										sc = c;
									}
								}
							}

							//the queue: queueRow/queueCol hold the cells, head = front, tail = next free place
							int queueRow[CELLS], queueCol[CELLS];
							int head = 0, tail = 0;
							powered[sr][sc] = true;
							queueRow[tail] = sr;
							queueCol[tail] = sc;
							tail++;

							while (head < tail) {
								int r = queueRow[head];
								int c = queueCol[head];
								head++;
								int t = type[r][c];
								int rot = rotation[r][c];

								for (int d = 0;d < DIRS;d++) {
									int r2 = r, c2 = c;
									if (d == 0)
										r2 = r - 1;
									if (d == 1)
										c2 = c + 1;
									if (d == 2)
										r2 = r + 1;
									if (d == 3)
										c2 = c - 1;

									if (r2 >= 0 && r2 < ROWS && c2 >= 0 && c2 < COLS) {
										if (!powered[r2][c2]) {
											int back = (d + 2) % 4;
											int t2 = type[r2][c2];
											int rot2 = rotation[r2][c2];
											bool open1 = BASE_OPEN[t][(d - rot + 4) % 4];
											bool open2 = BASE_OPEN[t2][(back - rot2 + 4) % 4];
											if (open1 && open2) {
												powered[r2][c2] = true;
												queueRow[tail] = r2;
												queueCol[tail] = c2;
												tail++;
											}
										}
									}
								}
							}

							poweredTiles = 0;
							poweredBatteries = 0;
							for (int r = 0;r < ROWS;r++) {
								for (int c = 0;c < COLS;c++) {
									if (powered[r][c]) {
										if (type[r][c] == BATTERY)
											poweredBatteries++;
										else if (type[r][c] != SOURCE)
											poweredTiles++;
									}
								}
							}
						}

						if (stage == 0)
							strcat(message, " No Circuit yet.");
						if (stage > bestStage)
							bestStage = stage;
						if (stage >= 2)
							cascades++;


						//|=============================================|
						//| M6 winning, losing and highscores (D6 & D7) |
						//|=============================================|
						if (score >= target) {
							bonus = movesLeft * BONUS_PER_MOVE;
							score += bonus;
							int moveUse = LEVEL_MOVES[levelIndex] - movesLeft;
							cout << "\n\033[92m*** LEVEL COMPLETE! ***\033[0m\n" << "Score " << score - bonus << " + bonus " << bonus << " (" << movesLeft << " moves left x 10) = " << score << endl;
							cout << "Moves used: " << moveUse << "   Best stage: " << bestStage << "    Cascades: " << cascades << endl;

							levelOver = true;

							int i;
							if (count < MAX_SCORES) {
								i = count;
								count++;
							}
							else if (score > hsScore[MAX_SCORES - 1])
								i = MAX_SCORES - 1;
							else
								i = -1;

							if (i >= 0) {
								cout << "Your score is in the high-score table!\n";
								strcpy(hsName[i], name);
								hsScore[i] = score;
								hsLevel[i] = levelIndex + 1;

								while (i > 0 && hsScore[i - 1] < hsScore[i]) {
									char tempname[NAME_SIZE];
									strcpy(tempname, hsName[i]);
									strcpy(hsName[i], hsName[i - 1]);
									strcpy(hsName[i - 1], tempname);

									int tempScore = hsScore[i];
									hsScore[i] = hsScore[i - 1];
									hsScore[i - 1] = tempScore;

									int tempLevel = hsLevel[i];
									hsLevel[i] = hsLevel[i - 1];
									hsLevel[i - 1] = tempLevel;

									i--;
								}
							}
						}
						else if (movesLeft == 0) {
							cout << "\n\033[91m*** OUT OF MOVES *** \033[0m\n" << "Score: " << score << " (target was " << target << ")\n";
							levelOver = true;
						}
					}
				}

				menu = 1;
			}
		}
	}


	return 0;
}