//
// Created by Marcel Auer on 04.03.2025.
//

#include "CLI.h"
#include <iostream>

#include <EasyGame.h>
#include <HardGame.h>
#include <NormalGame.h>
#include <vector>

/**
 * @brief Constructs a CLI interface for the game.
 *
 * Initializes the CLI with a unique pointer to a Game instance.
 *
 * @param game A unique pointer to the Game instance to be used.
 */
CLI::CLI(std::unique_ptr<Game> game) : Interface(std::move(game)) {}

/**
 * @brief Starts the game loop for the CLI interface.
 *
 * Handles user input, validates guesses, and updates the game state.
 * Displays appropriate messages for invalid input, game progress, and
 * the final result (win or lose).
 */
void CLI::start() {
  // game loop
  while (!game->guessLimitReached() && !game->won()) {
    printGameHeader();

    printState();

    std::string word;
    std::array<int, 5> check_result{};
    bool valid = false;

    while (!valid) {
      if (!m_guesses.empty()) {
        game->printWrongLetters();
      }
      std::cout << "Enter your guess: ";
      std::cin >> word;
      if (word.length() != 5) {
        std::cout << "Invalid word length. Please enter a 5 letter word."
                  << std::endl;
      } else {
        try {
          check_result = game->enterWord(word);
          valid = true;
        } catch (const GreenLetterNotReusedException& e) {
          valid = false;
          std::cout << e.what() << std::endl;
        } catch (const YellowLetterNotReusedException& e) {
          valid = false;
          std::cout << e.what() << std::endl;
        } catch (const NotAValidWordException& e) {
          valid = false;
          std::cout << e.what() << std::endl;
        }
      }
    }
    m_guesses.push_back(word);
    m_results.push_back(check_result);
  }

  if (game->won()) {
    printGameHeader();
    printState();
    std::cout << "Congratulations! You won!" << std::endl;
  } else {
    printGameHeader();
    printState();
    std::cout << "You lost! To try again, restart the game." << std::endl;
    game->printWordleSolution();
  }
}

/**
 * @brief Prints the game header to the console.
 *
 * Clears the screen and displays general game information, including
 * the game mode and the number of guesses left.
 */
void CLI::printGameHeader() const {
  // clear screen
  std::cout << "\033\033";
  // a bunch of new lines
  for (int i = 0; i < 50; i++) {
    std::cout << std::endl;
  }

  // print general information and state
  std::cout << "A game of Wordle" << std::endl;
  // print game mode by checking the instance of the game
  if (dynamic_cast<NormalGame*>(game.get())) {
    std::cout << "Mode: Normal" << std::endl;
  } else if (dynamic_cast<EasyGame*>(game.get())) {
    std::cout << "Mode: Easy" << std::endl;
  } else {
    std::cout << "Mode: Hard" << std::endl;
  }
  // print the number of guesses left followed by two new lines
  std::cout << "Guesses left: " << game->guessLimit() - game->usedGuesses()
            << std::endl
            << std::endl;
}
