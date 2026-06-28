#include "../include/WordleSolver.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

#include "WordleGame.h"

WordleSolver::WordleSolver(std::unique_ptr<WordleGame> m_game) {
    if (m_game->wordList.empty()) {
        throw WordListEmptyException();
    }
    m_feedbackStrategy = std::make_unique<FeedbackStrategy>();
    allWords = m_game->wordList;
    possibleWords = allWords;
}

/**
 * @brief Calculates the Shannon entropy for a given guess word based on the current possible solutions.
 * The formula used is: H(X) = -Σ p(x) * log2(p(x)), where p(x) is the probability of each pattern.
 * The probability p(x) is calculated as the count of each pattern divided by the total number of possible words.
 * @param guess The guess word.
 * @param possibleWords The current set of possible solution words.
 * @return The expected entropy value.
 */
double WordleSolver::calculateEntropy(const std::string& guess, const std::vector<std::string>& possibleWords) const {
  // TODO: Implement the method for calculating the entropy of a guess
  std::vector<Feedback> result;
  std::unordered_map<std::string, int> elemente;
  std::string result_str;

  //collecting feedback
  for (const std::string& word : possibleWords) {
    result = FeedbackStrategy::calculateFeedback(guess, word);
    result_str = feedbackToString(result);
    elemente[result_str] ++;
  }
  double entropy = 0;
  double probability = 0;
  double size = possibleWords.size();
  //calculate entropy
  for (auto counts : elemente) {
    probability = counts.second/size;
    entropy += probability *::log2(probability);
  }
  return -entropy;
}

/**
 * @brief Determines the next best guess word based on maximum entropy.
 *
 * This function evaluates all remaining possible words, calculates the Shannon entropy
 * for each as a guess, and selects the word with the highest expected information gain.
 * It prints detailed entropy information for each candidate and returns the best guess.
 *
 * @throws NoValidGuessesLeftException if there are no possible words left to guess.
 * @return The next guess word with the highest entropy, or an empty string if none found.
 */
std::string WordleSolver::nextGuess() {
    std::vector<std::pair<std::string, double>> entropyResults;
    if (possibleWords.empty()) {
      throw WordListEmptyException();
    }
    for (std::string guess : possibleWords) {
      double entropy = calculateEntropy(guess, possibleWords);
      entropyResults.push_back(std::make_pair(guess, entropy));
    }
    //sorting list
    std::sort(entropyResults.begin(), entropyResults.end(),
           [](const auto& a, const auto& b) {
               return a.second < b.second;
           });
  printGuessingInfo();
  printBestGuess(entropyResults.back().first);
  return entropyResults.back().first;
}

/**
 * @brief Updates the list of possible words based on the feedback from a guess.
 *        Filters out words that contain absent letters and match the feedback pattern.
 * @param guess The guessed word.
 * @param feedback The feedback vector for the guess.
 * @throws GuessEmptyException if the guess is empty.
 * @throws FeedbackEmptyException if the feedback vector is empty.
 * @throws DifferentLengthOfGuessAndFeedbackException if the guess and feedback lengths do not match.
 */
void WordleSolver::updatePossibleWords(const std::string& guess, const std::vector<Feedback>& feedback) {
  if (guess.empty()) {
    throw GuessEmptyException();
  }
  if (feedback.empty()) {
    throw FeedbackEmptyException();
  }
  if (guess.size() != feedback.size()) {
    throw DifferentLengthOfGuessAndFeedbackException("");
  }
  addAbsentLetters(guess, feedback);
  std::vector<std::string> tempPossibleWorlds;
  bool erase = false;
  for (std::string word : possibleWords) {
    for (char letter : word) {
      if (absentLetters.find(letter) != absentLetters.end()) {
        erase = true;
      }

    }
    if (!erase) {
      tempPossibleWorlds.push_back(word);
    }
    erase = false;
  }
  possibleWords = tempPossibleWorlds;
}

/**
 * @brief Adds letters to the absentLetters set based on the guess and feedback.
 *        Letters are added only if they are marked as Absent and not present elsewhere as Correct or Present.
 * @param guess The guessed word.
 * @param feedback The feedback vector for the guess.
 */
void WordleSolver::addAbsentLetters(const std::string& guess, const std::vector<Feedback>& feedback) {
  int index = -1;
  bool charDouble = false;
  for (char guessChar : guess) {
    index ++;
    if (feedback[index] == Feedback::Absent) {
      int index2 = -1;
      for (char letterChar : guess) {
        index2 ++;
        if ((guessChar == letterChar) && (feedback[index2] != Feedback::Absent)) {
          charDouble = true;
        }
      }
      if (!charDouble) {
        absentLetters.insert(guessChar);
      }
      charDouble = false;
    }
  }


}

/**
 * @brief Generates the feedback pattern for a given guess and solution word.
 *
 * Uses the current feedback strategy to calculate the feedback vector,
 * indicating for each letter whether it is correct, present, or absent.
 *
 * @param guess The guessed word.
 * @param solution The actual solution word.
 * @return A vector of Feedback enums representing the feedback pattern.
 */
std::vector<Feedback> WordleSolver::feedbackPattern(const std::string& guess, const std::string& solution) const {

  std::vector<Feedback> result = {Feedback::Absent,Feedback::Absent,Feedback::Absent,Feedback::Absent,Feedback::Absent};
  std::string guess_removle = guess;
  std::string solution_removle = solution;
  if (guess.length() != 5 || solution.length() != 5) {
    throw NotAFiveLetterWordException("Wrong Size");
  }
  for (int i = 0; i < 5; i++) {
    if (guess[i] == solution[i]) {
      result[i] = Feedback::Correct;
      guess_removle[i] = '0';
      solution_removle[i] = '1';
    }
  }
  for (int i= 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (guess_removle[i] == solution_removle[j]) {
        result[i] = Feedback::Present;
        guess_removle[i] = '0';
        solution_removle[j] = '1';
      }
    }
  }
  return result;
}


/**
 * @brief Converts a feedback vector to a string representation.
 * @param feedback The feedback vector.
 * @return A string encoding the feedback pattern.
 */
std::string WordleSolver::feedbackToString(const std::vector<Feedback>& feedback) {
    std::string s;
    for (auto f : feedback) {
        if (f == Feedback::Correct) s += '2';
        else if (f == Feedback::Present) s += '1';
        else s += '0';
    }
    return s;
}

/**
 * @brief Prints information about the current guessing state.
 *        Displays the number of possible solutions remaining.
 */
void WordleSolver::printGuessingInfo() const {
  std::cout << "[INFO] Determining the next guess..." << std::endl;
  std::cout << "[INFO] " << possibleWords.size() << " possible solutions remaining." << std::endl;
}

/**
 * @brief Prints the entropy results for the remaining possible words.
 * @param entropyResults A vector of pairs containing words and their corresponding entropy values.
 */
void WordleSolver::printEntropyResults(const std::vector<std::pair<std::string, double>>& entropyResults) {
  std::cout << "[INFO] Entropy results for remaining possible words (sorted):" << std::endl;
  for (const auto& [word, entropy] : entropyResults) {
    std::ostringstream oss;
    oss << "  Entropy for \"" << word << "\": ";
    if (entropy < 0.01 && entropy > 0.0) {
      oss << std::scientific << entropy << " bits";
    } else {
      oss << std::fixed << entropy << " bits";
    }
    std::cout << oss.str() << std::endl;
  }
}

/**
 * @brief Prints the best guess word based on maximum entropy.
 * @param guess The best guess word.
 */
void WordleSolver::printBestGuess(const std::string& guess) {
    std::cout << "[INFO] Best guess: \"" << guess << "\"" << std::endl;
}

/**
 * @brief Prints an error message when no guess with maximum entropy could be found.
 */
void WordleSolver::printErrorNoMaximumEntropy() {
    std::cerr << "[ERROR] Could not find a guess word with maximum entropy!" << std::endl;
}