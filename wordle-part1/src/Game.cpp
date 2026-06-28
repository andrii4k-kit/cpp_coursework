//
// Created by Marcel Auer 24.05.2025.
//

#include "Game.h"


/**
 * @brief Checks if the guess limit has been reached.
 *
 * @return true if the number of guesses is greater than or equal to the limit, false otherwise.
 */
bool Game::guessLimitReached()
{
    return m_guesses >= m_guessLimit;
}

/**
 * @brief Returns the number of guesses used.
 *
 * @return The number of guesses used.
 */
int Game::usedGuesses()
{
    return m_guesses;
}

/**
 * @brief Returns the guess limit.
 *
 * @return The maximum number of allowed guesses.
 */
int Game::guessLimit()
{
    return m_guessLimit;
}

/**
 * @brief Checks if the player has won the game.
 *
 * @return true if the player has won, false otherwise.
 */
bool Game::won()
{
    return m_won;
}

/**
 * @brief Prints the wrong letters to the console.
 *
 * Displays all letters that were guessed but are not in the solution.
 */
void Game::printWrongLetters() const
{
    std::cout << "Wrong letters: ";
    for (const char& letter : wrong_letters)
    {
        std::cout << letter << " ";
    }
    std::cout << std::endl;
}

/**
 * @brief Adds a wrong letter to the set of wrong letters.
 *
 * @param letter The letter to add.
 */
void Game::addWrongLetter(const char letter)
{
    wrong_letters.insert(letter);
}

/**
 * @brief Prints the correct solution to the console.
 *
 * Displays the solution word the player was supposed to guess.
 */
void Game::printWordleSolution() const
{
    std::cout << "Correct answer: " << m_wordle->solution << std::endl;
}

std::string Game::Checkword(std::string word) const {

  // Check if the word has exactly 5 letters
  if (word.length() != 5) {
    throw NotAFiveLetterWordException("The length is wrong");
  }

  // Check if are all letters in alphabet
  for (char ch : word) {
    if (!isalpha(ch)) {
      throw WordContainsNonLetterException("The letter is wrong");
    }
  }

  if (m_guesses == m_guessLimit) {
    throw GuessLimitReachedException();
  }

  std::string new_word = word;
  // Convert all characters in the word to lowercase
  for (int i = 0; i<5; i++) {
    new_word[i] = std::tolower(word[i]);
  }
  return new_word;
}
