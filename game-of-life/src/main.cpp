#include <iostream>

#include "GameOfLife.h"

// Implementieren Sie ein Game of Life mit den in GameOfLife.h deklarierten Funktionen.
// Definieren Sie dazu die Funktionen in der Datei GameOfLife.cpp.
// Sie können zusätzlich eigene Hilfsfunktionen erstellen, um das Spiel vollständig umzusetzen.
// Die Spielfeldgröße kann über die Konstanten ROWS und COLS in der Header-Datei angepasst werden.


int main() {
  bool field[ROWS][COLS];
  bool nextField[ROWS][COLS];

  // Pointer on 2D Arrays
  bool (*oldF)[COLS] = field;
  bool (*newF)[COLS] = nextField;

  randomCulture(oldF);

  while (true) {

    printField(oldF); // Output ol Field
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        newF[i][j] = getNewState(oldF, i, j);
      }
    }
    std::swap(oldF, newF); // Swap the old and new arrays
  delay(500);
  }
return 0;
}