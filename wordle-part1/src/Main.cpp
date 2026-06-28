//
// Created by Marcel Auer on 24.05.2025.
//

#include <iostream>
#include <memory>
#include "CLI.h"
#include "Checker.h"
#include "EasyGame.h"
#include "Game.h"
#include "HardGame.h"
#include "Interface.h"
#include "NormalGame.h"
#include "Utils.h"
#include "Wordle.h"

/**
 * @brief Entry point of the Wordle game application.
 *
 * This function initializes the game based on command-line arguments,
 * sets up the game mode, and starts the game with either a human player
 * or a bot interface.
 *
 * @param argc The number of command-line arguments.
 * @param argv The array of command-line arguments.
 * @return An integer representing the exit status of the program.
 */
int main(const int argc, char* argv[]) {
  int seed =
      getRandomSeed();  ///< Random seed for generating the Wordle puzzle.
  int guessCount = 6;   ///< Default number of guesses allowed.
  enum class GameMode {
    Easy,
    Normal,
    Hard
  };                                   ///< Enum representing the game modes.
  GameMode gameMode = GameMode::Easy;  ///< Default game mode.

  // Parse command line arguments
  if (argc > 5) {
    std::cout << "Usage: " << argv[0]
              << " [seed (int)] [guesses (int)] [hard mode (bool)] [bot (bool)]"
              << std::endl;
    return 1;
  }
  // Check for invalid seed value
  if (argc > 1) {
    char* end;
    seed = std::strtol(argv[1], &end, 10);
    if (*end != '\0') {
      std::cerr << "Invalid seed value: " << argv[1] << std::endl;
      return 1;
    }
  }
  // Check for invalid guess count value
  if (argc > 2) {
    char* end;
    guessCount = std::strtol(argv[2], &end, 10);
    if (*end != '\0') {
      std::cerr << "Invalid guess count value: " << argv[2] << std::endl;
      return 1;
    }
  }
  // Check for invalid hard mode value
  if (argc > 3) {
    switch (std::stoi(argv[3])) {
      case 0:
        gameMode = GameMode::Easy;
        break;
      case 2:
        gameMode = GameMode::Hard;
        break;
      case 1:
      default:
        gameMode = GameMode::Normal;
        break;
    };
  }

  // Create new Wordle puzzle with random seed
  std::unique_ptr<Wordle> wordle = std::make_unique<Wordle>(seed);

  // Create new checker
  std::unique_ptr<Checker> checker = std::make_unique<Checker>();

  // Create game based on game mode
  std::unique_ptr<Game> game;
  switch (gameMode) {
    case GameMode::Hard:
      game = std::make_unique<HardGame>(guessCount, std::move(checker),
                                        std::move(wordle));
      break;
    case GameMode::Easy:
      game = std::make_unique<EasyGame>(guessCount, std::move(checker),
                                        std::move(wordle));
      break;
    case GameMode::Normal:
    default:
      game = std::make_unique<NormalGame>(guessCount, std::move(checker),
                                          std::move(wordle));
      break;
  }

  // Distinguish between bot and CLI (human player)
  // (right now only CLI is implemented)
  const std::unique_ptr<Interface> player = std::make_unique<CLI>(std::move(game));

  /* // Uncomment for debugging
  std::cout << "Bot: " << bot << std::endl;
  std::cout << "GameMode: " << gamemode << std::endl;
  std::cout << "Seed: " << seed << std::endl;
  std::cout << "Guesses: " << guessCount << std::endl;
  */

  player->start();  ///< Start the game.

  return 0;  ///< Exit the program successfully.
}