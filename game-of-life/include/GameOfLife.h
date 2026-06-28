#ifndef GameOfLife_H
#define GameOfLife_H
const int ROWS = 20;
const int COLS = 60;


void randomCulture(bool field[ROWS][COLS]);
int countLiveNeighbors(const bool field[ROWS][COLS], int row, int col);
bool getNewState(const bool field[ROWS][COLS], int row, int col);
void printField(const bool field[ROWS][COLS]);
void delay(int milliseconds);
#endif //GameOfLife_H