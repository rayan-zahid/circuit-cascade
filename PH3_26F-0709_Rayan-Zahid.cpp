//============================================
//		CIRCUIT CASCADE 
//	 PF LAB SEMESTER PROJECT
//		    PHASE 3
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
#include<fstream>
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

const char HIGHSCORE_FILE[] = "highscores.txt";
const int LEVEL_LOST = 0, LEVEL_WON = 1, LEVEL_QUIT = -1;


bool readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);
bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int& type, int& rot);
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS], int toType[][COLS], int toRot[][COLS]);
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
int resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);
void displayBoard(const int type[][COLS], const int rot[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int score, int target, int hintsLeft, const int type[][COLS], const int rot[][COLS], const char message[]);
void showHelp();
void showHowToPlay();
bool addHighScore(char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& count, const char name[], int score, int level);
void showHighScores(const char hsName[][NAME_SIZE], const int hsScore[], const int hsLevel[], int count);
void saveHighScores(const char hsName[][NAME_SIZE], const int hsScore[], const int hsLevel[], int count);
bool loadHighScores(char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& count);
int playLevel(int level, const char name[], int& finalScore);


int main() {
	srand((unsigned)time(0));
	char name[NAME_SIZE] = { '\0' };
	char hsName[MAX_SCORES][NAME_SIZE] = { '\0' };
	int hsScore[MAX_SCORES] = { 0 }, hsLevel[MAX_SCORES] = { 0 };
	int count = 0, menu = 1, choice = 0, finalScore = 0;
	loadHighScores(hsName, hsScore, hsLevel, count);
	cout << setfill('=') << setw(62) << '=' << endl;
	cout << "\033[93m   C I R C U I T   C A S C A D E\033[0m\n";
	cout << "   Connect the source to the batteries. Trigger cascades.\n";
	cout << setw(62) << '=';
	cout << setfill(' ');
	menu = readPlayerName(name) ? 1 : 0;
	while (menu > 0) {
		if (menu == 1) {
			cout << "\nMAIN MENU\n";
			cout << "  1  Play a level\n  2  How to Play\n";
			cout << "  3  High Scores\n  0  Exit";
			choice = readMenuChoice(0, 3);
			if (choice == 2)
				showHowToPlay();
			else if (choice == 3)
				showHighScores(hsName, hsScore, hsLevel, count);
			else
				menu = (choice == 1) ? 2 : 0;
		}
		else {
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0;i < LEVELS;i++) {
				cout << ' ' << i + 1 << ' ';
				cout << left << setw(14) << LEVEL_NAME[i];
				cout << left << setw(5) << "moves" << right << setw(3) << LEVEL_MOVES[i];
				cout << setw(8) << "target" << right << setw(5) << LEVEL_TARGET[i];
				cout << setw(9) << "hints " << LEVEL_HINTS[i];
				cout << '\n';
			}
			cout << " 0 Back";
			choice = readMenuChoice(0, LEVELS);
			menu = (choice == -1) ? 0 : 1;
			if (choice > 0 && playLevel(choice - 1, name, finalScore) == LEVEL_WON && addHighScore(hsName, hsScore, hsLevel, count, name, finalScore, choice)) {
				cout << "Your score is in the high-score table!\n";
				saveHighScores(hsName, hsScore, hsLevel, count);
			}
		}
	}
	return 0;
}

// Reads one line from the keyboard into line returns false at the end of the input
bool readLine(char line[])
{
	if (!cin.getline(line, LINE_SIZE))
		return false;
	return true;
}

// Removes the spaces at the beginning and at the end of text.
void trimSpaces(char text[])
{
	while (text[0] == ' ') {
		for (int i = 0;i < (int)strlen(text);i++)
			text[i] = text[i + 1];
	}
	int last = (int)strlen(text) - 1;
	while (last >= 0 && text[last] == ' ') {
		text[last] = '\0';
		last--;
	}
}

// Splits line into words at the spaces and stores them in words. Returns how many words the line has.
int splitTokens(const char line[], char words[][TOKEN_SIZE])
{
	int n = 0;
	int pos = 0, len = (int)strlen(line);
	while (pos < len) {
		while (pos < len && line[pos] == ' ')
			pos++;
		if (pos < len) {
			int k = 0;
			while (pos < len && line[pos] != ' ') {
				if (n < MAX_TOKENS && k < TOKEN_SIZE - 1) {
					words[n][k] = line[pos];
					k++;
				}
				pos++;
			}
			if (n < MAX_TOKENS)
				words[n][k] = '\0';
			n++;
		}
	}
	return n;
}

// Changes every small letter of text to a capital letter.
void toUpperText(char text[])
{
	for (int i = 0;text[i] != '\0';i++) {
		if (text[i] >= 'a' && text[i] <= 'z')
			text[i] = (char)(text[i] - 'a' + 'A');
	}
}

//Digits to number; false if not all digits.
bool parseInt(const char text[], int& value) {
	value = 0;
	if (text[0] == 0)
		return false;

	for (int i = 0;text[i] != '\0';i++) {
		if (text[i] < '0' || text[i]>'9')
			return false;
		if (value <= 99)
			value = value * 10 + (text[i] - '0');
	}
	return true;
}

//The name rules
bool isValidName(const char line[]) {
	int letters = 0, lineLength = (int)strlen(line);
	for (int i = 0;i < lineLength;i++) {
		if ((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z'))
			letters++;
		else if (line[i] != ' ' && (line[i] < '0' || line[i]> '9'))
			return false;
	}

	if (lineLength >= 1 && lineLength <= 20 && letters >= 1)
		return true;
	return false;
}

//Ask until valid
bool readPlayerName(char name[]) {
	char line[LINE_SIZE];
	while (true) {
		cout << "\nEnter your name: ";
		if (!readLine(line))
			return false;
		trimSpaces(line);
		if (isValidName(line)) {
			strcpy(name, line);
			cout << "Welcome, " << line << "!\n";
			return true;
		}
		else {
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.";
		}
	}
}

// Asks "Choice: " until the player types a  number from low to high
int readMenuChoice(int low, int high)
{
	char line[LINE_SIZE];
	int choice = 0;
	while (true) {
		cout << "\nChoice: ";
		if (!readLine(line))
			return -1;
		trimSpaces(line);
		if (!parseInt(line, choice))
			cout << "\nPlease type a number.";
		else if (choice < low || choice > high)
			cout << "\nPlease choose a number from " << low << " to " << high << ".";
		else
			return choice;
	}
}
//U R D L to a direction, or -1.
int parseDirection(const char token[])
{
	if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0)
		return UP;
	if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0)
		return RIGHT;
	if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0)
		return DOWN;
	if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0)
		return LEFT;
	return -1;
}

// Is the cell (r, c) on the board?
bool isInside(int r, int c)
{
	return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

//this tile open toward direction dir
bool opensToward(int type, int rot, int dir)
{
	return BASE_OPEN[type][(dir - rot + 4) % 4];
}

//tile (r,c) and its neighbour in direction dir connected
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir)
{
	int r2 = r + ROW_STEP[dir];
	int c2 = c + COL_STEP[dir];
	if (!isInside(r2, c2))
		return false;
	return opensToward(type[r][c], rot[r][c], dir) && opensToward(type[r2][c2], rot[r2][c2], (dir + 2) % 4);
}

//pick random tile (weighted)
void randomTile(int& type, int& rot)
{
	int pick = rand() % 100;
	if (pick < 30)
		type = STRAIGHT;
	else if (pick < 65)
		type = CORNER;
	else if (pick < 90)
		type = TEE;
	else
		type = CROSS;
	rot = rand() % 4;
}

// Copies the board (types and rotations) from the first pair of arrays into the second pair
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS], int toType[][COLS], int toRot[][COLS])
{
	for (int r = 0;r < ROWS;r++) {
		for (int c = 0;c < COLS;c++) {
			toType[r][c] = fromType[r][c];
			toRot[r][c] = fromRot[r][c];
		}
	}
}

//// Builds the start board of a level. bild again if it contains a circuit(max. START_TRIES)
void startLevel(int level, int type[][COLS], int rot[][COLS])
{
	bool powered[ROWS][COLS];
	int batteries = 0;
	int tries = 0;
	bool hasCircuit = true;
	int boardNo = (DEV_TEST + 3) % 4;

	while (tries < START_TRIES && hasCircuit) {
		tries++;
		for (int r = 0;r < ROWS;r++) {
			for (int c = 0;c < COLS;c++) {
				if (DEV_TEST != 0) {
					char code = TEST_BOARD[boardNo][r][2 * c];
					for (int k = 0;k < TILE_TYPES;k++) {
						if (TILE_CODE[k] == code)
							type[r][c] = k;
					}
					rot[r][c] = TEST_BOARD[boardNo][r][2 * c + 1] - '0';
				}
				else if (LEVEL_LAYOUT[level][r][c] == 'S') {
					type[r][c] = SOURCE;
					rot[r][c] = 0;
				}
				else if (LEVEL_LAYOUT[level][r][c] == 'B') {
					type[r][c] = BATTERY;
					rot[r][c] = 0;
				}
				else {
					randomTile(type[r][c], rot[r][c]);
				}
			}
		}
		findNetwork(type, rot, powered, batteries);
		hasCircuit = (batteries > 0 && DEV_TEST == 0);
	}
}

// Finds every tile that receives energy from the source and fills powered and returns number of powered tiles
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries)
{
	int queueRow[CELLS], queueCol[CELLS];
	int head = 0, tail = 0;

	//nothing is powered, except the source, which starts the queue
	for (int r = 0;r < ROWS;r++) {
		for (int c = 0;c < COLS;c++) {
			powered[r][c] = false;
			if (type[r][c] == SOURCE) {
				powered[r][c] = true;
				queueRow[tail] = r;
				queueCol[tail] = c;
				tail++;
			}
		}
	}

	//take a cell from the front, power its connected neighbours and add them at the back
	while (head < tail) {
		int r = queueRow[head];
		int c = queueCol[head];
		head++;
		for (int d = 0;d < DIRS;d++) {
			if (isConnected(type, rot, r, c, d)) {
				int r2 = r + ROW_STEP[d];
				int c2 = c + COL_STEP[d];
				if (!powered[r2][c2]) {
					powered[r2][c2] = true;
					queueRow[tail] = r2;
					queueCol[tail] = c2;
					tail++;
				}
			}
		}
	}

	//counting the powered wire tiles and the powered batteries
	int tiles = 0;
	batteries = 0;
	for (int r = 0;r < ROWS;r++) {
		for (int c = 0;c < COLS;c++) {
			if (powered[r][c]) {
				if (type[r][c] == BATTERY)
					batteries++;
				else if (type[r][c] != SOURCE)
					tiles++;
			}
		}
	}
	return tiles;
}

//can tile (r,c) be rotated? return true if yes otherwise false and copy msg
bool checkRotate(const int type[][COLS], int r, int c, char message[])
{
	if (!isInside(r, c)) {
		strcpy(message, "Row and column must be 1 to 8.");
		return false;
	}
	if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
		strcpy(message, "That tile is fixed and cannot be rotated.");
		return false;
	}
	if (type[r][c] == CROSS) {
		strcpy(message, "A cross looks the same in every direction. Rotating it does nothing.");
		return false;
	}
	return true;
}

//can tile (r,c) be swapped with its neighbor? return true if yes otherwise false and copy msg
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[])
{
	int r2 = r + ROW_STEP[dir];
	int c2 = c + COL_STEP[dir];
	if (!isInside(r, c) || !isInside(r2, c2)) {
		strcpy(message, "Both tiles must be on the board.");
		return false;
	}
	int t1 = type[r][c], t2 = type[r2][c2];
	if (t1 == SOURCE || t1 == BATTERY || t2 == SOURCE || t2 == BATTERY) {
		strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
		return false;
	}
	//identical = the same open side in all 4 directions
	bool same = true;
	for (int d = 0;d < DIRS;d++) {
		if (opensToward(t1, rot[r][c], d) != opensToward(t2, rot[r2][c2], d))
			same = false;
	}
	if (same) {
		strcpy(message, "The two tiles are identical. Swapping them changes nothing.");
		return false;
	}
	return true;
}

//rotate tile (r,c) 90 degree clockwise
void doRotate(int rot[][COLS], int r, int c)
{
	rot[r][c] = (rot[r][c] + 1) % 4;
}

//exchange tile (r,c) with its neigbhor in direction dir
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir)
{
	int r2 = r + ROW_STEP[dir];
	int c2 = c + COL_STEP[dir];
	int tempType = type[r][c];
	int tempRot = rot[r][c];
	type[r][c] = type[r2][c2];
	rot[r][c] = rot[r2][c2];
	type[r2][c2] = tempType;
	rot[r2][c2] = tempRot;
}

//cascade loop and replaces best stage and return stage
int resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage)
{
	bool powered[ROWS][COLS];
	int batteries = 0;
	int stage = 0;
	int tiles = findNetwork(type, rot, powered, batteries);

	while (batteries > 0 && stage < MAX_STAGES) {
		stage++;
		int multiplier = stage;
		if (multiplier > MAX_MULTIPLIER)
			multiplier = MAX_MULTIPLIER;

		int points = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
		score += points;
		cout << "\n\033[92mStage " << stage << ": " << tiles << " tiles, " << batteries << " batteries, " << points << " points\033[0m\n";

		//every powered wire tile (not S, B) becomes a new random tile
		for (int r = 0;r < ROWS;r++) {
			for (int c = 0;c < COLS;c++) {
				if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
					randomTile(type[r][c], rot[r][c]);
			}
		}
		tiles = findNetwork(type, rot, powered, batteries);
	}
	if (stage > bestStage)
		bestStage = stage;
	return stage;
}

//try moves on copy board and build the hint
bool findHint(const int type[][COLS], const int rot[][COLS], char message[])
{
	int tType[ROWS][COLS], tRot[ROWS][COLS];
	bool powered[ROWS][COLS];
	char reason[LINE_SIZE];                 
	int batteries = 0;
	int bestTiles = findNetwork(type, rot, powered, batteries);     
	int bestKind = -1, bestRow = 0, bestCol = 0;                  
	bool circuit = false;

	for (int r = 0;r < ROWS && !circuit;r++) {
		for (int c = 0;c < COLS && !circuit;c++) {
			for (int m = 0;m < 3 && !circuit;m++) {
				copyBoard(type, rot, tType, tRot);

				//do the move on the copy, only if it is legal
				bool legal;
				if (m == 0) {
					legal = checkRotate(tType, r, c, reason);
					if (legal)
						doRotate(tRot, r, c);
				}
				else {
					int dir = (m == 1) ? RIGHT : DOWN;
					legal = checkSwap(tType, tRot, r, c, dir, reason);
					if (legal)
						doSwap(tType, tRot, r, c, dir);
				}

				if (legal) {
					int tiles = findNetwork(tType, tRot, powered, batteries);
					if (batteries > 0) {
						circuit = true;
						bestKind = m;
						bestRow = r;
						bestCol = c;
					}
					else if (tiles > bestTiles) {
						bestTiles = tiles;
						bestKind = m;
						bestRow = r;
						bestCol = c;
					}
				}
			}
		}
	}

	//building the message
	if (bestKind == -1) {
		strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
		return false;
	}
	strcpy(message, "Hint: ");
	strcat(message, bestKind == 0 ? "R " : "S ");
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
	return true;
}

// Draws the board with columns number above and below
void displayBoard(const int type[][COLS], const int rot[][COLS])
{
	const char numbers[] = "\033[96m      1    2    3    4    5    6    7    8\033[0m\n";
	bool powered[ROWS][COLS];
	int batteries = 0;
	findNetwork(type, rot, powered, batteries);

	cout << numbers;
	for (int r = 0;r < ROWS;r++) {
		for (int k = 1;k <= 3;k++) {
			if (k == 2)
				cout << "\033[96m " << r + 1 << "  \033[0m";
			else
				cout << "    ";
			for (int c = 0;c < COLS;c++) {
				int t = type[r][c];
				bool openUp = opensToward(t, rot[r][c], UP);
				bool openRight = opensToward(t, rot[r][c], RIGHT);
				bool openDown = opensToward(t, rot[r][c], DOWN);
				bool openLeft = opensToward(t, rot[r][c], LEFT);

				if (k == 2) {
					//the middle line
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
					else if (t == STRAIGHT && openUp)
						cout << "|";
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
					//the top and bottom line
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
	cout << numbers;
}

//shows header, board and the message with command list
void displayScreen(int level, const char name[], int movesLeft, int score, int target, int hintsLeft, const int type[][COLS], const int rot[][COLS], const char message[])
{
	cout << setfill('=') << setw(62) << '=' << endl;
	cout << setfill(' ');
	cout << "\033[97m LEVEL " << level + 1 << ": " << setw(10) << LEVEL_NAME[level] << "\033[0m";
	cout << setw(15) << "Player: " << name << endl;
	if (movesLeft <= 5)
		cout << " Moves left: \033[91m" << movesLeft << "/" << LEVEL_MOVES[level] << "\033[0m";
	else
		cout << " Moves left: \033[97m" << movesLeft << "/" << LEVEL_MOVES[level] << "\033[0m";
	cout << setw(11) << "Score: " << "\033[93m" << setw(4) << score << "/" << setw(4) << target << "\033[0m";
	cout << setw(10) << "Hints: " << hintsLeft;
	cout << endl;
	cout << setfill('=') << setw(62) << '=' << endl << endl << setfill(' ');

	displayBoard(type, rot);

	cout << endl << "\033[97m" << message << "\033[0m" << endl;
	cout << "Commands: R row col | S row col U/D/L/R | H = Hint | HELP | Q = Quit" << endl;
}

// Prints the command list 
void showHelp()
{
	cout << "\nCommands:\n";
	cout << "  R row col         rotate a tile\n";
	cout << "  S row col U/D/L/R swap a tile with its neighbour\n";
	cout << "  H                 hint\n";
	cout << "  HELP              this list\n";
	cout << "  Q                 quit the level\n";
}

// Prints "How to play" screen 
void showHowToPlay()
{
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
	cout << right;
}

//put highscore in the table. largest first. returns false if the table is full and the score is not higher than the lowest one
bool addHighScore(char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& count, const char name[], int score, int level)
{
	int i;
	if (count < MAX_SCORES) {
		i = count;
		count++;
	}
	else if (score > hsScore[MAX_SCORES - 1])
		i = MAX_SCORES - 1;
	else
		return false;

	strcpy(hsName[i], name);
	hsScore[i] = score;
	hsLevel[i] = level;

	//move the new entry up while the one above has a lower score
	while (i > 0 && hsScore[i - 1] < hsScore[i]) {
		char tempName[NAME_SIZE];
		strcpy(tempName, hsName[i]);
		strcpy(hsName[i], hsName[i - 1]);
		strcpy(hsName[i - 1], tempName);

		int tempScore = hsScore[i];
		hsScore[i] = hsScore[i - 1];
		hsScore[i - 1] = tempScore;

		int tempLevel = hsLevel[i];
		hsLevel[i] = hsLevel[i - 1];
		hsLevel[i - 1] = tempLevel;

		i--;
	}
	return true;
}

// print the highscore table or a message if no level has been completed yet
void showHighScores(const char hsName[][NAME_SIZE], const int hsScore[], const int hsLevel[], int count)
{
	if (count == 0) {
		cout << "\n\033[93mNo levels completed yet.\033[0m\n";
		return;
	}
	cout << "\nHIGH SCORES\n";
	for (int i = 0;i < count;i++) {
		cout << setw(3) << i + 1 << "  " << left << setw(22) << hsName[i] << right << setw(6) << hsScore[i] << "  Level " << hsLevel[i] << '\n';
	}
}

//write in highscores.txt count, name on one line and score and level on another line
void saveHighScores(const char hsName[][NAME_SIZE], const int hsScore[], const int hsLevel[], int count)
{
	ofstream out(HIGHSCORE_FILE);
	if (!out) {
		cout << "Warning: could not save " << HIGHSCORE_FILE << ".\n";
		return;
	}
	out << count << "\n";
	for (int i = 0;i < count;i++)
		out << hsName[i] << "\n" << hsScore[i] << " " << hsLevel[i] << "\n";
}

//loads table from highscore.txt 
bool loadHighScores(char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& count)
{
	count = 0;
	ifstream in(HIGHSCORE_FILE);
	if (!in)
		return true;

	//read into temporary arrays and check every value
	char tName[MAX_SCORES][NAME_SIZE];
	int tScore[MAX_SCORES], tLevel[MAX_SCORES];
	int n = 0;
	bool good = static_cast<bool>(in >> n) && n >= 0 && n <= MAX_SCORES;
	if (good)
		in.ignore(1000, '\n');

	for (int i = 0;i < n && good;i++) {
		in.getline(tName[i], NAME_SIZE);
		if (in.fail() || !isValidName(tName[i])) {
			good = false;
		}
		else {
			in >> tScore[i] >> tLevel[i];
			if (in.fail() || tScore[i] < 0 || tLevel[i] < 1 || tLevel[i] > LEVELS)
				good = false;
			else
				in.ignore(1000, '\n');
		}
	}

	if (!good) {
		cout << "\nWarning: highscores.txt is damaged. Starting with an empty high-score table.\n";
		return false;
	}

	//everything is good: insert one by one, so even an unsorted file gives a sorted table
	for (int i = 0;i < n;i++)
		addHighScore(hsName, hsScore, hsLevel, count, tName[i], tScore[i], tLevel[i]);
	return true;
}

// Plays one level. draws the screen, reads commands and ends with a win, a loss or a quit
// The final score (with the bonus when the level is won) is given back in finalScore
// Returns LEVEL_WON, LEVEL_LOST or LEVEL_QUIT
int playLevel(int level, const char name[], int& finalScore)
{
	int movesLeft = LEVEL_MOVES[level];
	int target = LEVEL_TARGET[level];
	int hintsLeft = LEVEL_HINTS[level];
	int type[ROWS][COLS] = { 0 }, rotation[ROWS][COLS] = { 0 };
	int score = 0, bestStage = 0, cascades = 0;
	char message[LINE_SIZE] = "OK. Build a path from S to a Battery B";
	char line[LINE_SIZE];
	char word[MAX_TOKENS][TOKEN_SIZE];

	startLevel(level, type, rotation);
	finalScore = 0;

	while (true) {
		displayScreen(level, name, movesLeft, score, target, hintsLeft, type, rotation, message);
		message[0] = '\0';

		cout << "> ";
		if (!readLine(line))
			return LEVEL_QUIT;
		trimSpaces(line);
		toUpperText(line);
		int n = splitTokens(line, word);
		bool moveUsed = false;

		if (n == 0) {
			strcpy(message, "Type a command. HELP shows the list.");
		}
		else if (strcmp(word[0], "R") == 0 || strcmp(word[0], "ROTATE") == 0) {
			int num[2] = { 0, 0 };
			bool allNumbers = n == 3 && parseInt(word[1], num[0]) && parseInt(word[2], num[1]);
			if (!allNumbers) {
				strcpy(message, "Usage: R row col");
			}
			else if (checkRotate(type, num[0] - 1, num[1] - 1, message)) {
				doRotate(rotation, num[0] - 1, num[1] - 1);
				strcpy(message, "OK. Rotated the tile at row ");
				strcat(message, word[1]);
				strcat(message, ", column ");
				strcat(message, word[2]);
				strcat(message, ".");
				moveUsed = true;
			}
		}
		else if (strcmp(word[0], "S") == 0 || strcmp(word[0], "SWAP") == 0) {
			int num[2] = { 0, 0 };
			bool allNumbers = n == 4 && parseInt(word[1], num[0]) && parseInt(word[2], num[1]);
			int dir = -1;
			if (n == 4)
				dir = parseDirection(word[3]);
			if (!allNumbers || dir == -1) {
				strcpy(message, "Usage: S row col U/D/L/R");
			}
			else if (checkSwap(type, rotation, num[0] - 1, num[1] - 1, dir, message)) {
				doSwap(type, rotation, num[0] - 1, num[1] - 1, dir);
				strcpy(message, "OK. Swapped the two tiles.");
				moveUsed = true;
			}
		}
		else if (strcmp(word[0], "H") == 0 || strcmp(word[0], "HINT") == 0) {
			if (hintsLeft == 0) {
				strcpy(message, "No hints left in this level.");
			}
			else {
				hintsLeft--;
				findHint(type, rotation, message);
			}
		}
		else if (strcmp(word[0], "HELP") == 0) {
			showHelp();
		}
		else if (strcmp(word[0], "Q") == 0 || strcmp(word[0], "QUIT") == 0) {
			cout << "Quit this level? Your score will not be saved. (Y/N): ";
			if (!readLine(line))
				return LEVEL_QUIT;
			toUpperText(line);
			if (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0)
				return LEVEL_QUIT;
			strcpy(message, "OK. Back to the game.");
		}
		else {
			strcpy(message, "Unknown command. Type HELP for the list.");
		}

		//only an accepted move uses a move
		if (moveUsed) {
			movesLeft--;
			int stages = resolveCascades(type, rotation, score, bestStage);
			if (stages == 0)
				strcat(message, " No circuit yet.");
			if (stages >= 2)
				cascades++;

			if (score >= target) {
				int bonus = movesLeft * BONUS_PER_MOVE;
				score += bonus;
				cout << "\n\033[92m*** LEVEL COMPLETE! ***\033[0m\n" << "Score " << score - bonus << " + bonus " << bonus << " (" << movesLeft << " moves left x 10) = " << score << endl;
				cout << "Moves used: " << LEVEL_MOVES[level] - movesLeft << "   Best stage: " << bestStage << "    Cascades: " << cascades << endl;
				finalScore = score;
				return LEVEL_WON;
			}
			if (movesLeft == 0) {
				cout << "\n\033[91m*** OUT OF MOVES *** \033[0m\n" << "Score: " << score << " (target was " << target << ")\n";
				finalScore = score;
				return LEVEL_LOST;
			}
		}
	}
}

