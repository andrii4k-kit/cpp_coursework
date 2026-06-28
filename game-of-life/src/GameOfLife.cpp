#include "GameOfLife.h"
#include <chrono>
#include <iostream>
#include <random>
#include <thread>

using namespace std;

//bool isAlive(bool field[ROWS][COLS], int row, int col ) {}

void randomCulture(bool field[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      field[i][j] = (rand() % 100 < 30);
    }
  }
}

bool getNewState(const bool field[ROWS][COLS], int row, int col) {
  int neighbours = countLiveNeighbors(field, row, col);

      if (field[row][col] && neighbours < 2 ) {
          return  false; // Underpopulation
      } else if (field[row][col] && (neighbours == 2 ||neighbours == 3)){
          return true; // Survival
      } else if (field[row][col] && neighbours > 3) {
              return false; // Overpopulation
      } else if (!field[row][col] && neighbours == 3) {
             return true; // Reproduction
      }
      return false;
  }

  int countLiveNeighbors(const bool field[ROWS][COLS], int row, int col) {
    int alive = 0;
      if (col > 0 && field[row][col-1]) alive++; // testing left
      if (col < COLS - 1 && field[row][col+1]) alive++; // testing right
      if (row > 0 && field[row-1][col]) alive++; // testing above
      if (row < ROWS - 1 && field[row+1][col]) alive++; // testing below
      if (col > 0 && row > 0 && field[row-1][col-1]) alive++; // testing left above
      if (col > 0 && row < ROWS - 1 && field[row+1][col-1]) alive++; // testing left below
      if (col < COLS - 1 && row < ROWS - 1 && field[row+1][col+1]) alive++; // testing right below
      if (col < COLS - 1 && row > 0 && field[row-1][col+1]) alive++; // testing right above
  return alive;

  }

  void printField(const bool field[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      cout << (field[i][j] ? "o" : ".") << " ";
    }
    cout << endl;
  }
}

void delay(int milliseconds) {
  std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
