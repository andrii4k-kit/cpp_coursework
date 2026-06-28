//
// Created by Marcel Auer on 04.03.2025.
//

#include "HardGame.h"
#include "Interface.h"

/**
 * @brief Processes the player's word guess and returns the result.
 *
 * This method performs several checks:
 * 1. Verifies that the entered word has exactly 5 letters.
 * 2. Checks if the word contains only letters.
 * 3. Checks if the maximum number of guesses has been reached.
 * 4. Converts the entered word to lowercase.
 * 5. Checks if the entered word is a valid guess.
 * 6. Compares the entered word with the solution and checks:
 *    - If correct letters from the previous round are reused.
 *    - If yellow letters from the previous round are reused.
 * 7. Updates the game state (e.g., number of guesses, win status).
 *
 * @param word The word entered by the player to be checked.
 * @return An array of 5 values representing the status of each letter compared
 *         to the solution:
 *         - 0: Letter does not appear in the solution.
 *         - 1: Letter appears in the solution but in the wrong position.
 *         - 2: Letter is correct and in the correct position.
 *
 * @throws NotAFiveLetterWordException If the entered word does not have exactly 5 letters.
 * @throws WordContainsNonLetterException If the entered word contains non-letter characters.
 * @throws GuessLimitReachedException If the maximum number of guesses has been reached.
 * @throws NotAValidWordException If the entered word is not a valid guess.
 * @throws GreenLetterNotReusedException If correct letters from the previous round are not reused.
 * @throws YellowLetterNotReusedException If yellow letters from the previous round are not reused.
 */


std::array<int, 5> HardGame::enterWord(std::string word) {
  // TODO: Implement the method for entering a word in HardGame.
  //throw std::logic_error("HardGame::enterWord is not implemented yet.");
  //checks length of input
  if (word.length() != 5) {
    throw NotAFiveLetterWordException("not a 5 character input");
  }


  //convert to lowercase
  std::string lowcaseguess = word;
  for (int i = 0; i < 5; i++) {
    if (word[i] >= 'A' && word[i] <= 'Z') {
      lowcaseguess[i] = word[i] + ('a' - 'A');
    }
  }
  //checks if guess contains only letters
  int onlyletter = 0;
  for (int i = 0; i < 5; i++) {
    if (std::isalpha(word[i])) {
      onlyletter++;
    }
  }
  if (onlyletter != 5) {
    throw WordContainsNonLetterException(word);
  }




  //checks if guess is included in solution words
  if (m_wordle->wordle_valid_guesses.find(lowcaseguess) == m_wordle->wordle_valid_guesses.end()) {
    throw NotAValidWordException(lowcaseguess);
  }

  //increment used guesses and throw guesslimit_excepction
  m_guesses++;
  if (m_guesses == (m_guessLimit+1)) {
    throw GuessLimitReachedException();
  }

  // checks if green is used

  int GreenUsedPlace = 0;
  for (int i = 0; i < 5; i++) {
    bool GreenUsed = false;
    if (lastRes[i] == 2) {
      if (lastGuess[i] == lowcaseguess[i]) {
        GreenUsed = true;
        GreenUsedPlace = i;
      }
      if (!GreenUsed) {
        throw GreenLetterNotReusedException(lowcaseguess[GreenUsedPlace]);
      }
    }
  }

  // // checks if yellow guess is used
  bool yellowUsed = false;
  for (int i = 0; i < 5; i++) {
    if (lastRes[i] == 1) {
      for (int j = 0; j < 5; j++) {
        if (lastGuess[i] == lowcaseguess[j]) {
          yellowUsed = true;
        }
      }
      if (!yellowUsed) {
        throw YellowLetterNotReusedException(lowcaseguess[i]);
      }
    }
  }

  //check if won
  std::array<int, 5> result_easy = m_checker->check(lowcaseguess,  m_wordle->solution);
  int result_count = 0;
  for (int i = 0; i < 5; i++) {
    if (result_easy[i] == 2) {
      result_count++;
    }
  }
  if (result_count == 5) {
    m_won = true;;
  }
  lastRes = m_checker->check(lowcaseguess,  m_wordle->solution);
  lastGuess = lowcaseguess;
  return m_checker->check(lowcaseguess,  m_wordle->solution);
}
