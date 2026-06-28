// GameOfLifeTests.cpp
#include "GameOfLife.h"


#include <catch2/catch_test_macros.hpp>


TEST_CASE("countLiveNeighbors counts correctly", "[countLiveNeighbors]") {
  bool field[ROWS][COLS] = {};

  // Eine lebendige Zelle in der Mitte
  field[5][5] = true;

  // Nachbarn setzen
  field[4][4] = true; // oben links
  field[4][5] = true; // oben
  field[4][6] = true; // oben rechts
  field[5][4] = true; // links
  field[5][6] = true; // rechts
  field[6][4] = true; // unten links
  field[6][5] = true; // unten
  field[6][6] = true; // unten rechts

  SECTION("Center cell has 8 neighbors") {
    REQUIRE(countLiveNeighbors(field, 5, 5) == 8);
  }

  SECTION("Corner cell has 3 neighbors") {
    REQUIRE(countLiveNeighbors(field, 4, 4) == 3);
  }

  SECTION("Empty field has 0 neighbors") {
    bool empty[ROWS][COLS] = {};
    REQUIRE(countLiveNeighbors(empty, 0, 0) == 0);
  }
}

TEST_CASE("getNewState applies rules correctly", "[getNewState]") {
  bool field[ROWS][COLS] = {};

  SECTION("Live cell with 2 neighbors survives") {
    field[5][5] = true;
    field[5][4] = true;
    field[5][6] = true;
    REQUIRE(getNewState(field, 5, 5) == true);
  }

  SECTION("Live cell with 1 neighbor dies") {
    field[5][5] = true;
    field[5][4] = true;
    REQUIRE(getNewState(field, 5, 5) == false);
  }

  SECTION("Dead cell with 3 neighbors becomes alive") {
    field[5][4] = true;
    field[5][6] = true;
    field[4][5] = true;
    REQUIRE(getNewState(field, 5, 5) == true);
  }

  SECTION("Dead cell with 2 neighbors stays dead") {
    field[5][4] = true;
    field[5][6] = true;
    REQUIRE(getNewState(field, 5, 5) == false);
  }
}

TEST_CASE("randomCulture fills the field with some alive cells", "[randomCulture]") {
  bool field[ROWS][COLS] = {};
  randomCulture(field);

  int aliveCount = 0;
  for (int i = 0; i < ROWS; ++i)
    for (int j = 0; j < COLS; ++j)
      if (field[i][j]) aliveCount++;

  REQUIRE(aliveCount > 0);            // Es gibt lebendige Zellen
  REQUIRE(aliveCount < ROWS * COLS);  // Es gibt auch tote Zellen
}


TEST_CASE("randomCulture generates different patterns on multiple calls", "[randomCulture]") {
  bool field1[ROWS][COLS] = {};
  bool field2[ROWS][COLS] = {};

  randomCulture(field1);
  randomCulture(field2);

  int sameCount = 0;

  for (int i = 0; i < ROWS; ++i)
    for (int j = 0; j < COLS; ++j)
      if (field1[i][j] == field2[i][j])
        ++sameCount;

  int total = ROWS * COLS;
  REQUIRE(sameCount < total); // nicht identisch
}
