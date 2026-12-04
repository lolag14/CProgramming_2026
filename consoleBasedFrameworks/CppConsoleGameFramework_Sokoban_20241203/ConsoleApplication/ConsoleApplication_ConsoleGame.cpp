#include "MyUtil.h"
#include <cwchar>
#define _USE_MATH_DEFINES
#include <cmath>
#include "KMatrix2.h"
#include <complex>
#include <Windows.h>
#include <WinUser.h>
#include <strsafe.h>
#include "KInput.h"
#include <chrono>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#define EMPTY		0
#define WALL		1
#define BOX			2
#define GOAL		3

const int MAX_ROWS = 64;
const int MAX_COLS = 64;
const int MAX_LEVELS = 64;
const int MAX_UNDO = 1024;
const int BOARD_VIEW_WIDTH = 36;
const int BOARD_VIEW_HEIGHT = 15;
const int BOARD_VIEW_X = 2;
const int BOARD_VIEW_Y = 4;
double g_drawScale = 1.0;

struct LevelData
{
	char name[64];
	int rows, cols;
	int board[MAX_ROWS][MAX_COLS];
	int boardLayer2[MAX_ROWS][MAX_COLS];
	int startPlayerX, startPlayerY;
	int totalGoals, totalBoxes, initialScore;
};

struct MoveRecord
{
	int prevPlayerX, prevPlayerY, prevScore;
	int prevMoveCount, prevPushCount;
	double prevElapsedTime;
	bool movedBox, wasLevelCleared;
	int boxFromX, boxFromY, boxToX, boxToY;
};

struct GameState
{
	LevelData levels[MAX_LEVELS];
	int levelCount, currentLevel;
	char sourceFile[260];
	int rows, cols;
	int board[MAX_ROWS][MAX_COLS];
	int boardLayer2[MAX_ROWS][MAX_COLS];
	int playerX, playerY, score, totalGoals;
	int moveCount, pushCount, resetCount;
	double levelElapsedTime;
	bool isLevelCleared, isAllCleared;
	int summaryPage;
	bool clearedFlags[MAX_LEVELS];
	double clearTimes[MAX_LEVELS];
	int clearMoves[MAX_LEVELS];
	MoveRecord undoStack[MAX_UNDO];
	int undoTop;
	char statusLine[128], statusLine2[128];
	bool isGameLoop, soundEnabled;
};

GameState g_game;

void SetStatus(const char* message)
{
	snprintf(g_game.statusLine, sizeof(g_game.statusLine), "%s", message);
}

void SetStatusDetail(const char* message)
{
	snprintf(g_game.statusLine2, sizeof(g_game.statusLine2), "%s", message);
}

void InitializeGameState()
{
	std::memset(&g_game, 0, sizeof(g_game));
	g_game.isGameLoop = true;
	g_game.soundEnabled = true;
	SetStatus("Loading levels...");
}

bool IsLevelHeader(const char* line)
{
	return _strnicmp(line, "Level", 5) == 0
		&& (line[5] == ' ' || line[5] == '\t');
}

void TrimLineEnding(char* line)
{
	size_t length = strlen(line);
	while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r'))
		line[--length] = '\0';
}

bool IsBlankLine(const char* line)
{
	for (; *line != '\0'; ++line) {
		if (!isspace(static_cast<unsigned char>(*line)))
			return false;
	}
	return true;
}

bool FinalizeLevel(LevelData& level, bool hasAt, int atX, int atY,
	bool hasPlayer, int playerX, int playerY, char* error, size_t errorSize)
{
	if (level.rows == 0)
		return true;
	if (g_game.levelCount >= MAX_LEVELS) {
		snprintf(error, errorSize, "The file contains more than %d levels.", MAX_LEVELS);
		return false;
	}
	if (level.rows > BOARD_VIEW_HEIGHT || level.cols > BOARD_VIEW_WIDTH) {
		snprintf(error, errorSize, "Level dimensions exceed the console board area (%d x %d).",
			BOARD_VIEW_HEIGHT, BOARD_VIEW_WIDTH);
		return false;
	}
	if (!hasAt && !hasPlayer) {
		snprintf(error, errorSize, "A level must contain one '@' or 'P' player.");
		return false;
	}
	if (level.totalGoals == 0 || level.totalBoxes != level.totalGoals) {
		snprintf(error, errorSize, "Each level must have the same nonzero number of goals and boxes.");
		return false;
	}

	level.startPlayerX = hasAt ? atX : playerX;
	level.startPlayerY = hasAt ? atY : playerY;
	if (level.name[0] == '\0')
		snprintf(level.name, sizeof(level.name), "Level %d", g_game.levelCount);
	g_game.levels[g_game.levelCount++] = level;
	return true;
}

bool LoadLevelsFromFile(const char* filePath)
{
	FILE* file = nullptr;
	if (fopen_s(&file, filePath, "r") != 0 || file == nullptr) {
		fprintf(stderr, "Unable to open level file: %s\n", filePath);
		return false;
	}

	LevelData current = {};
	bool hasAt = false, hasPlayer = false;
	int atX = -1, atY = -1, playerX = -1, playerY = -1;
	char line[512];
	char error[160] = "";
	int lineNumber = 0;
	while (fgets(line, sizeof(line), file) != nullptr) {
		++lineNumber;
		const size_t bytesRead = strlen(line);
		if (bytesRead == sizeof(line) - 1 && line[bytesRead - 1] != '\n' && !feof(file)) {
			snprintf(error, sizeof(error), "Line %d is too long.", lineNumber);
			break;
		}
		TrimLineEnding(line);
		const size_t lineLength = strlen(line);

		if (IsBlankLine(line) || IsLevelHeader(line)) {
			if (!FinalizeLevel(current, hasAt, atX, atY, hasPlayer, playerX, playerY,
				error, sizeof(error))) {
				break;
			}
			std::memset(&current, 0, sizeof(current));
			hasAt = hasPlayer = false;
			atX = atY = playerX = playerY = -1;
			if (IsLevelHeader(line)) {
				if (strlen(line) >= sizeof(current.name)) {
					snprintf(error, sizeof(error), "Level name on line %d is too long.", lineNumber);
					break;
				}
				strcpy_s(current.name, sizeof(current.name), line);
			}
			continue;
		}

		if (current.rows >= MAX_ROWS) {
			snprintf(error, sizeof(error), "Level on line %d exceeds %d rows.", lineNumber, MAX_ROWS);
			break;
		}
		if (lineLength > MAX_COLS) {
			snprintf(error, sizeof(error), "Level row on line %d exceeds %d columns.", lineNumber, MAX_COLS);
			break;
		}

		const int row = current.rows;
		const int columns = static_cast<int>(strlen(line));
		if (columns > current.cols)
			current.cols = columns;
		for (int col = 0; col < columns; ++col) {
			switch (line[col]) {
			case '#':
				current.board[row][col] = WALL;
				break;
			case '.':
			case ' ':
				current.board[row][col] = EMPTY;
				break;
			case 'O':
				current.board[row][col] = GOAL;
				++current.totalGoals;
				break;
			case '$':
				current.boardLayer2[row][col] = BOX;
				++current.totalBoxes;
				break;
			case '*':
				current.board[row][col] = GOAL;
				current.boardLayer2[row][col] = BOX;
				++current.totalGoals;
				++current.totalBoxes;
				++current.initialScore;
				break;
			case '@':
				if (hasAt) {
					snprintf(error, sizeof(error), "Multiple '@' players on line %d.", lineNumber);
					break;
				}
				hasAt = true;
				atX = col;
				atY = row;
				break;
			case 'P':
				if (hasPlayer) {
					snprintf(error, sizeof(error), "Multiple 'P' players on line %d.", lineNumber);
					break;
				}
				hasPlayer = true;
				playerX = col;
				playerY = row;
				break;
			default:
				snprintf(error, sizeof(error), "Invalid map symbol '%c' on line %d.", line[col], lineNumber);
				break;
			}
			if (error[0] != '\0')
				break;
		}
		if (error[0] != '\0')
			break;
		++current.rows;
	}

	if (error[0] == '\0' && ferror(file))
		snprintf(error, sizeof(error), "Read error in level file.");
	if (error[0] == '\0')
		FinalizeLevel(current, hasAt, atX, atY, hasPlayer, playerX, playerY,
			error, sizeof(error));
	fclose(file);

	if (error[0] != '\0') {
		fprintf(stderr, "%s:%d: %s\n", filePath, lineNumber, error);
		return false;
	}
	if (g_game.levelCount == 0) {
		fprintf(stderr, "The level file contains no levels: %s\n", filePath);
		return false;
	}
	if (strlen(filePath) >= sizeof(g_game.sourceFile)) {
		fprintf(stderr, "Level file path exceeds %zu characters.\n", sizeof(g_game.sourceFile) - 1);
		return false;
	}
	strcpy_s(g_game.sourceFile, sizeof(g_game.sourceFile), filePath);
	return true;
}

void DrawLine(double x, double y, double x2, double y2, char ch)
{
    KVector2 center{ g_width / 2.0, g_height / 2.0 };
    ScanLine(int(x * g_drawScale + center.x), int(-y * g_drawScale + center.y)
        , int(x2 * g_drawScale + center.x), int(-y2 * g_drawScale + center.y), ch);
}

void DrawLine(KVector2 v0, KVector2 v1, char ch)
{
    KVector2 center{ g_width / 2.0, g_height / 2.0 };
    ScanLine(int(v0.x * g_drawScale + center.x), int(-v0.y * g_drawScale + center.y)
        , int(v1.x * g_drawScale + center.x), int(-v1.y * g_drawScale + center.y), ch);
}

bool IsInsideBoard(int x, int y)
{
	return x >= 0 && x < g_game.cols && y >= 0 && y < g_game.rows;
}

bool IsWallOrOutside(int x, int y)
{
	return !IsInsideBoard(x, y) || g_game.board[y][x] == WALL;
}

void PlayCue(DWORD frequency, DWORD duration)
{
	if (g_game.soundEnabled)
		Beep(frequency, duration);
}

void RecomputeAllCleared()
{
	g_game.isAllCleared = g_game.levelCount > 0;
	for (int i = 0; i < g_game.levelCount; ++i) {
		if (!g_game.clearedFlags[i]) {
			g_game.isAllCleared = false;
			break;
		}
	}
}

void RecordCurrentLevelClear()
{
	g_game.isLevelCleared = true;
	g_game.clearedFlags[g_game.currentLevel] = true;
	g_game.clearTimes[g_game.currentLevel] = g_game.levelElapsedTime;
	g_game.clearMoves[g_game.currentLevel] = g_game.moveCount;
	RecomputeAllCleared();
	if (g_game.isAllCleared) {
		g_game.summaryPage = 0;
		SetStatus("All stages cleared!");
		SetStatusDetail("Press ESC to quit.");
		PlayCue(880, 140);
	}
	else {
		SetStatus("Stage cleared!");
		SetStatusDetail("Press ENTER or N for the next stage.");
		PlayCue(740, 100);
	}
}

bool LoadStage(int index)
{
	if (index < 0 || index >= g_game.levelCount)
		return false;

	const LevelData& level = g_game.levels[index];
	g_game.currentLevel = index;
	g_game.rows = level.rows;
	g_game.cols = level.cols;
	std::memcpy(g_game.board, level.board, sizeof(g_game.board));
	std::memcpy(g_game.boardLayer2, level.boardLayer2, sizeof(g_game.boardLayer2));
	g_game.playerX = level.startPlayerX;
	g_game.playerY = level.startPlayerY;
	g_game.score = level.initialScore;
	g_game.totalGoals = level.totalGoals;
	g_game.moveCount = 0;
	g_game.pushCount = 0;
	g_game.resetCount = 0;
	g_game.levelElapsedTime = 0.0;
	g_game.undoTop = 0;
	g_game.isLevelCleared = false;
	g_game.isAllCleared = false;

	if (g_game.clearedFlags[index]) {
		g_game.isLevelCleared = true;
		SetStatus("This stage was already cleared.");
		SetStatusDetail("Use N/P to choose a stage or ESC to quit.");
	}
	else if (g_game.score == g_game.totalGoals) {
		SetStatus("Stage already complete.");
		SetStatusDetail("Press ENTER or N for the next stage.");
		RecordCurrentLevelClear();
	}
	else {
		SetStatus("Playing... Push '$' boxes onto 'O' goals.");
		SetStatusDetail("");
	}
	RecomputeAllCleared();
	return true;
}

void ResetCurrentLevel()
{
	const int currentLevel = g_game.currentLevel;
	const int resetCount = g_game.resetCount + 1;
	g_game.clearedFlags[currentLevel] = false;
	g_game.clearTimes[currentLevel] = 0.0;
	g_game.clearMoves[currentLevel] = 0;
	LoadStage(currentLevel);
	g_game.resetCount = resetCount;
	SetStatus("LEVEL RESET! Board, moves, and timer restored.");
	SetStatusDetail("Try again. Press Z to undo a single step.");
	PlayCue(440, 80);
}

bool UndoMove()
{
	if (g_game.undoTop <= 0)
		return false;

	const MoveRecord record = g_game.undoStack[--g_game.undoTop];
	if (record.movedBox) {
		g_game.boardLayer2[record.boxToY][record.boxToX] = EMPTY;
		g_game.boardLayer2[record.boxFromY][record.boxFromX] = BOX;
	}
	g_game.playerX = record.prevPlayerX;
	g_game.playerY = record.prevPlayerY;
	g_game.score = record.prevScore;
	g_game.moveCount = record.prevMoveCount;
	g_game.pushCount = record.prevPushCount;
	g_game.levelElapsedTime = record.prevElapsedTime;
	g_game.isLevelCleared = record.wasLevelCleared;
	if (!record.wasLevelCleared) {
		g_game.clearedFlags[g_game.currentLevel] = false;
		g_game.clearTimes[g_game.currentLevel] = 0.0;
		g_game.clearMoves[g_game.currentLevel] = 0;
	}
	RecomputeAllCleared();
	SetStatus("Move undone.");
	SetStatusDetail("");
	return true;
}

bool HasCornerDeadlock()
{
	for (int y = 0; y < g_game.rows; ++y) {
		for (int x = 0; x < g_game.cols; ++x) {
			if (g_game.boardLayer2[y][x] != BOX || g_game.board[y][x] == GOAL)
				continue;
			const bool verticalWall = IsWallOrOutside(x, y - 1) || IsWallOrOutside(x, y + 1);
			const bool horizontalWall = IsWallOrOutside(x - 1, y) || IsWallOrOutside(x + 1, y);
			if (verticalWall && horizontalWall)
				return true;
		}
	}
	return false;
}

bool VerifyCornerDeadlockDetection()
{
	int originalBoxes[MAX_ROWS][MAX_COLS];
	std::memcpy(originalBoxes, g_game.boardLayer2, sizeof(originalBoxes));
	std::memset(g_game.boardLayer2, 0, sizeof(g_game.boardLayer2));

	bool detectedCorner = false;
	for (int y = 0; y < g_game.rows && !detectedCorner; ++y) {
		for (int x = 0; x < g_game.cols; ++x) {
			if (g_game.board[y][x] != EMPTY)
				continue;
			const bool verticalWall = IsWallOrOutside(x, y - 1) || IsWallOrOutside(x, y + 1);
			const bool horizontalWall = IsWallOrOutside(x - 1, y) || IsWallOrOutside(x + 1, y);
			if (verticalWall && horizontalWall) {
				g_game.boardLayer2[y][x] = BOX;
				detectedCorner = HasCornerDeadlock();
				break;
			}
		}
	}

	std::memset(g_game.boardLayer2, 0, sizeof(g_game.boardLayer2));
	bool goalIsSafe = false;
	for (int y = 0; y < g_game.rows && !goalIsSafe; ++y) {
		for (int x = 0; x < g_game.cols; ++x) {
			if (g_game.board[y][x] == GOAL) {
				g_game.boardLayer2[y][x] = BOX;
				goalIsSafe = !HasCornerDeadlock();
				break;
			}
		}
	}
	std::memcpy(g_game.boardLayer2, originalBoxes, sizeof(originalBoxes));
	return detectedCorner && goalIsSafe;
}

void SaveUndoRecord(const MoveRecord& record)
{
	if (g_game.undoTop == MAX_UNDO) {
		memmove(g_game.undoStack, g_game.undoStack + 1,
			sizeof(g_game.undoStack[0]) * (MAX_UNDO - 1));
		--g_game.undoTop;
	}
	g_game.undoStack[g_game.undoTop++] = record;
}

bool TryMove(int dx, int dy)
{
	if (g_game.isLevelCleared)
		return false;

	const int targetX = g_game.playerX + dx;
	const int targetY = g_game.playerY + dy;
	if (!IsInsideBoard(targetX, targetY) || g_game.board[targetY][targetX] == WALL) {
		SetStatus("Blocked by a wall.");
		SetStatusDetail("Stuck? Press R to reset or Z to undo.");
		return false;
	}

	MoveRecord record = {};
	record.prevPlayerX = g_game.playerX;
	record.prevPlayerY = g_game.playerY;
	record.prevScore = g_game.score;
	record.prevMoveCount = g_game.moveCount;
	record.prevPushCount = g_game.pushCount;
	record.prevElapsedTime = g_game.levelElapsedTime;
	record.wasLevelCleared = g_game.isLevelCleared;

	const bool pushingBox = g_game.boardLayer2[targetY][targetX] == BOX;
	if (pushingBox) {
		const int boxToX = targetX + dx;
		const int boxToY = targetY + dy;
		if (!IsInsideBoard(boxToX, boxToY)
			|| g_game.board[boxToY][boxToX] == WALL
			|| g_game.boardLayer2[boxToY][boxToX] == BOX) {
			SetStatus("Box is blocked.");
			SetStatusDetail("Stuck? Press R to reset or Z to undo.");
			return false;
		}

		record.movedBox = true;
		record.boxFromX = targetX;
		record.boxFromY = targetY;
		record.boxToX = boxToX;
		record.boxToY = boxToY;
		g_game.boardLayer2[targetY][targetX] = EMPTY;
		g_game.boardLayer2[boxToY][boxToX] = BOX;
		if (g_game.board[boxToY][boxToX] == GOAL)
			++g_game.score;
		else if (g_game.board[targetY][targetX] == GOAL)
			--g_game.score;
		++g_game.pushCount;
	}

	g_game.playerX = targetX;
	g_game.playerY = targetY;
	++g_game.moveCount;
	SaveUndoRecord(record);

	if (g_game.score == g_game.totalGoals) {
		RecordCurrentLevelClear();
	}
	else if (pushingBox && HasCornerDeadlock()) {
		SetStatus("Warning: Box trapped in a corner!");
		SetStatusDetail("Press R to reset or Z to undo.");
		PlayCue(300, 180);
	}
	else {
		SetStatus(pushingBox ? "Box pushed." : "Playing... Push '$' boxes onto 'O' goals.");
		SetStatusDetail("");
		PlayCue(pushingBox ? 660 : 520, 20);
	}
	return true;
}

void DrawText(int x, int y, const char* text, int maxWidth)
{
	if (x < 0 || x >= g_width || y < 0 || y >= g_height || maxWidth <= 0)
		return;
	int width = maxWidth;
	if (width > g_width - x)
		width = g_width - x;
	for (int i = 0; i < width && text[i] != '\0'; ++i) {
		const unsigned char character = static_cast<unsigned char>(text[i]);
		PutCh(x + i, y, isprint(character) ? static_cast<char>(character) : '?');
	}
}

void DrawTextf(int x, int y, int maxWidth, const char* format, ...)
{
	char text[256];
	va_list args;
	va_start(args, format);
	std::vsnprintf(text, sizeof(text), format, args);
	va_end(args);
	DrawText(x, y, text, maxWidth);
}

void DrawHorizontalLine(int x, int y, int width, char symbol)
{
	for (int i = 0; i < width; ++i)
		PutCh(x + i, y, symbol);
}

void FormatTime(double seconds, char* buffer, size_t bufferSize)
{
	if (seconds < 0.0)
		seconds = 0.0;
	const int minutes = static_cast<int>(seconds / 60.0);
	const double remainingSeconds = seconds - minutes * 60.0;
	snprintf(buffer, bufferSize, "%02d:%05.2f", minutes, remainingSeconds);
}

int CountClearedLevels()
{
	int count = 0;
	for (int i = 0; i < g_game.levelCount; ++i) {
		if (g_game.clearedFlags[i])
			++count;
	}
	return count;
}

void DrawAllClearedScreen()
{
	const int levelsPerPage = 15;
	const int pageCount = (g_game.levelCount + levelsPerPage - 1) / levelsPerPage;
	const int firstLevel = g_game.summaryPage * levelsPerPage;
	DrawTextf(2, 0, 76, "CONSOLE SOKOBAN  |  ALL %d STAGES CLEARED  |  PAGE %d/%d",
		g_game.levelCount, g_game.summaryPage + 1, pageCount);
	DrawHorizontalLine(0, 1, g_width, '=');
	DrawText(2, 3, "STAGE CLEAR SUMMARY", 76);
	DrawText(2, 4, "Stage  Name                           Moves   Clear Time", 76);

	int totalMoves = 0;
	double totalTime = 0.0;
	for (int i = 0; i < g_game.levelCount; ++i) {
		totalMoves += g_game.clearMoves[i];
		totalTime += g_game.clearTimes[i];
		if (i >= firstLevel && i < firstLevel + levelsPerPage) {
			char timeText[32];
			FormatTime(g_game.clearTimes[i], timeText, sizeof(timeText));
			DrawTextf(2, 5 + i - firstLevel, 76, "%2d.     %-30s %5d   %s", i + 1,
				g_game.levels[i].name, g_game.clearMoves[i], timeText);
		}
	}
	char totalTimeText[32];
	FormatTime(totalTime, totalTimeText, sizeof(totalTimeText));
	DrawHorizontalLine(1, 21, 78, '-');
	DrawTextf(2, 22, 76, "TOTAL: %d moves   %s", totalMoves, totalTimeText);
	DrawTextf(2, 23, 76, "N/Right: next page  P/Left: previous page  M: sound %s  ESC: quit",
		g_game.soundEnabled ? "ON" : "OFF");
	DrawHorizontalLine(0, 24, g_width, '=');
}

void DrawGameWorld()
{
	if (g_game.isAllCleared) {
		DrawAllClearedScreen();
		DrawBuffer();
		return;
	}

	DrawText(2, 0, "CONSOLE SOKOBAN  |  CppConsoleGameFramework", 76);
	DrawHorizontalLine(0, 1, g_width, '=');
	DrawTextf(2, 2, BOARD_VIEW_WIDTH, "BOARD: %s (%dx%d)",
		g_game.levels[g_game.currentLevel].name, g_game.cols, g_game.rows);
	DrawText(41, 2, "STAGE INFO", 37);
	DrawHorizontalLine(0, 3, 39, '-');
	DrawHorizontalLine(40, 3, 39, '-');
	for (int y = 3; y < 23; ++y)
		PutCh(39, y, '|');

	const int boardX = BOARD_VIEW_X + (BOARD_VIEW_WIDTH - g_game.cols) / 2;
	const int boardY = BOARD_VIEW_Y + (BOARD_VIEW_HEIGHT - g_game.rows) / 2;
	for (int y = 0; y < g_game.rows; ++y) {
		for (int x = 0; x < g_game.cols; ++x) {
			char symbol = g_game.board[y][x] == WALL ? '#' : '.';
			if (g_game.board[y][x] == GOAL)
				symbol = 'O';
			if (g_game.boardLayer2[y][x] == BOX)
				symbol = g_game.board[y][x] == GOAL ? '*' : '$';
			if (x == g_game.playerX && y == g_game.playerY)
				symbol = '@';
			PutCh(boardX + x, boardY + y, symbol);
		}
	}
	DrawHorizontalLine(0, 19, 39, '-');

	const LevelData& level = g_game.levels[g_game.currentLevel];
	DrawTextf(41, 4, 37, "Stage: %d / %d", g_game.currentLevel + 1, g_game.levelCount);
	DrawText(41, 5, level.name, 37);
	DrawText(41, 6, g_game.sourceFile, 37);
	DrawText(41, 8, "PLAY STATUS", 37);
	DrawHorizontalLine(40, 9, 39, '-');
	DrawTextf(41, 10, 37, "Score: %d / %d   Resets: %d",
		g_game.score, g_game.totalGoals, g_game.resetCount);
	DrawTextf(41, 11, 37, "Moves: %d", g_game.moveCount);
	DrawTextf(41, 12, 37, "Pushes: %d", g_game.pushCount);
	char elapsedText[32];
	FormatTime(g_game.levelElapsedTime, elapsedText, sizeof(elapsedText));
	DrawTextf(41, 13, 37, "Time: %s%s", elapsedText,
		g_game.isLevelCleared ? " [CLEARED]" : "");
	DrawText(41, 15, "CONTROLS", 37);
	DrawHorizontalLine(40, 16, 39, '-');
	DrawText(41, 17, "Arrows / WASD : Move", 37);
	DrawText(41, 18, "R : Reset   Z : Undo", 37);
	DrawText(41, 19, "N / P : Next / Previous", 37);
	DrawText(41, 20, "M : Sound   ESC : Quit", 37);

	DrawText(2, 21, g_game.statusLine, 76);
	DrawText(2, 22, g_game.statusLine2, 76);
	int clearedMoves = 0;
	double clearedTime = 0.0;
	for (int i = 0; i < g_game.levelCount; ++i) {
		if (g_game.clearedFlags[i]) {
			clearedMoves += g_game.clearMoves[i];
			clearedTime += g_game.clearTimes[i];
		}
	}
	char clearedTimeText[32];
	FormatTime(clearedTime, clearedTimeText, sizeof(clearedTimeText));
	DrawTextf(2, 23, 76, "Cleared: %d/%d  |  Cleared Moves: %d  |  Cleared Time: %s",
		CountClearedLevels(), g_game.levelCount, clearedMoves, clearedTimeText);
	DrawHorizontalLine(0, 24, g_width, '=');
	DrawBuffer();
}

void Update(double elapsedTime)
{
	if (Input.GetKeyDown(VK_ESCAPE)) {
		g_game.isGameLoop = false;
		return;
	}
	if (Input.GetKeyDown('M')) {
		g_game.soundEnabled = !g_game.soundEnabled;
		SetStatus(g_game.soundEnabled ? "Sound effects enabled." : "Sound effects disabled.");
		SetStatusDetail("");
	}
	if (Input.GetKeyDown('R')) {
		ResetCurrentLevel();
		return;
	}
	if (Input.GetKeyDown('Z')) {
		if (!UndoMove()) {
			SetStatus("No move to undo.");
			SetStatusDetail("");
		}
		return;
	}
	if (g_game.isAllCleared) {
		const int pageCount = (g_game.levelCount + 14) / 15;
		if (Input.GetKeyDown('N') || Input.GetKeyDown(VK_RIGHT))
			g_game.summaryPage = (g_game.summaryPage + 1) % pageCount;
		else if (Input.GetKeyDown('P') || Input.GetKeyDown(VK_LEFT))
			g_game.summaryPage = (g_game.summaryPage + pageCount - 1) % pageCount;
		return;
	}
	if (Input.GetKeyDown('N') || (g_game.isLevelCleared
		&& (Input.GetKeyDown(VK_RETURN) || Input.GetKeyDown(VK_SPACE)))) {
		if (g_game.currentLevel + 1 < g_game.levelCount)
			LoadStage(g_game.currentLevel + 1);
		else if (g_game.isAllCleared)
			SetStatus("All stages cleared! Press ESC to quit.");
		else
			SetStatus("That was the final stage. Keep playing to clear it!");
		return;
	}
	if (Input.GetKeyDown('P')) {
		if (g_game.currentLevel > 0)
			LoadStage(g_game.currentLevel - 1);
		return;
	}

	if (!g_game.isLevelCleared)
		g_game.levelElapsedTime += elapsedTime;

	if (Input.GetKeyDown(VK_LEFT) || Input.GetKeyDown('A'))
		TryMove(-1, 0);
	else if (Input.GetKeyDown(VK_RIGHT) || Input.GetKeyDown('D'))
		TryMove(1, 0);
	else if (Input.GetKeyDown(VK_UP) || Input.GetKeyDown('W'))
		TryMove(0, -1);
	else if (Input.GetKeyDown(VK_DOWN) || Input.GetKeyDown('S'))
		TryMove(0, 1);
}

bool VerifyAllLevels()
{
	g_game.soundEnabled = false;
	for (int levelIndex = 0; levelIndex < g_game.levelCount; ++levelIndex) {
		if (!LoadStage(levelIndex)) {
			fprintf(stderr, "VERIFY FAILED: could not load level %d.\n", levelIndex);
			return false;
		}
		if (!VerifyCornerDeadlockDetection()) {
			fprintf(stderr, "VERIFY FAILED: corner deadlock check for level %d.\n", levelIndex);
			return false;
		}
		const int startX = g_game.playerX;
		const int startY = g_game.playerY;
		const int startScore = g_game.score;
		bool moved = false;
		const int moves[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };
		for (int i = 0; i < 4 && !moved; ++i)
			moved = TryMove(moves[i][0], moves[i][1]);
		if (!moved || !UndoMove()
			|| g_game.playerX != startX || g_game.playerY != startY
			|| g_game.score != startScore || g_game.moveCount != 0
			|| g_game.pushCount != 0
			|| memcmp(g_game.boardLayer2, g_game.levels[levelIndex].boardLayer2,
				sizeof(g_game.boardLayer2)) != 0) {
			fprintf(stderr, "VERIFY FAILED: move/undo check for level %d.\n", levelIndex);
			return false;
		}

		ResetCurrentLevel();
		if (g_game.playerX != g_game.levels[levelIndex].startPlayerX
			|| g_game.playerY != g_game.levels[levelIndex].startPlayerY
			|| g_game.score != g_game.levels[levelIndex].initialScore
			|| g_game.moveCount != 0 || g_game.pushCount != 0
			|| memcmp(g_game.board, g_game.levels[levelIndex].board, sizeof(g_game.board)) != 0
			|| memcmp(g_game.boardLayer2, g_game.levels[levelIndex].boardLayer2,
				sizeof(g_game.boardLayer2)) != 0) {
			fprintf(stderr, "VERIFY FAILED: reset check for level %d.\n", levelIndex);
			return false;
		}
	}
	printf("VERIFY PASSED: %d levels; movement, undo, and reset checks succeeded.\n",
		g_game.levelCount);
	return true;
}

bool ParseLevelIndex(const char* text, int& levelIndex)
{
	char* end = nullptr;
	const long value = strtol(text, &end, 10);
	if (text[0] == '\0' || end == text || *end != '\0' || value < 0 || value >= MAX_LEVELS)
		return false;
	levelIndex = static_cast<int>(value);
	return true;
}

void PrintUsage(const char* executable)
{
	fprintf(stderr,
		"Usage: %s <level-file> [-l <level-index>] [--verify]\n"
		"       %s -h | --help\n"
		"Options:\n"
		"  -l <number>  Start at a zero-based level index (default: 0).\n"
		"  --verify     Run level, move/undo, and reset checks, then exit.\n",
		executable, executable);
}

int main(int argc, char* argv[])
{
	InitializeGameState();
	const char* levelFilePath = nullptr;
	int startLevel = 0;
	bool verifyMode = false;
	for (int i = 1; i < argc; ++i) {
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
			PrintUsage(argv[0]);
			return 0;
		}
		if (strcmp(argv[i], "--verify") == 0) {
			verifyMode = true;
			continue;
		}
		if (strcmp(argv[i], "-l") == 0) {
			if (i + 1 >= argc || !ParseLevelIndex(argv[++i], startLevel)) {
				fprintf(stderr, "Invalid or missing value for -l.\n");
				PrintUsage(argv[0]);
				return 1;
			}
			continue;
		}
		if (argv[i][0] == '-') {
			fprintf(stderr, "Unknown option: %s\n", argv[i]);
			PrintUsage(argv[0]);
			return 1;
		}
		if (levelFilePath != nullptr) {
			fprintf(stderr, "Only one level file may be specified.\n");
			PrintUsage(argv[0]);
			return 1;
		}
		levelFilePath = argv[i];
	}
	if (levelFilePath == nullptr) {
		fprintf(stderr, "A level file path is required.\n");
		PrintUsage(argv[0]);
		return 1;
	}
	if (!LoadLevelsFromFile(levelFilePath))
		return 1;
	if (startLevel >= g_game.levelCount) {
		fprintf(stderr, "Start level %d is outside the loaded range 0-%d.\n",
			startLevel, g_game.levelCount - 1);
		return 1;
	}
	if (verifyMode)
		return VerifyAllLevels() ? 0 : 1;
	if (!LoadStage(startLevel))
		return 1;

	g_hwndConsole = GetConsoleWindow();
	g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	ShowCursor(false);
	ClearBuffer();
	DrawGameWorld();
	Input.Update(0.0);

	using Clock = std::chrono::steady_clock;
	Clock::time_point previous = Clock::now();
	while (g_game.isGameLoop) {
		const Clock::time_point current = Clock::now();
		const double elapsedTime = std::chrono::duration<double>(current - previous).count();
		previous = current;
		ClearBuffer();
		Input.Update(elapsedTime);
		Update(elapsedTime);
		Sleep(10);
		DrawGameWorld();
	}
	return 0;
}
