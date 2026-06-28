//
// Created by Marcel Auer on 27.02.2025.
//

#include "Wordle.h"
#include <vector>
#include <algorithm>

/**
 * @brief Constructs a Wordle object and initializes the game data.
 *
 * This constructor loads the solution words, valid guesses, and determines
 * the solution word based on the provided seed.
 *
 * @param seed An integer used to select the solution word.
 */
Wordle::Wordle(const int seed) {
  loadWordleSolutionWords();
  loadWordleValidGuesses();
  getWordleSolutionWord(seed);
}

/**
 * @brief Loads the solution words for the Wordle game.
 *
 * Reads words from the file `../data/word-bank.csv`, converts it to lowercase,
 * trims whitespace, and stores them in the `wordle_solution_words` set.
 */
void Wordle::loadWordleSolutionWords() {
  std::ifstream file("../data/word-bank.csv"); // read a file

  // Check if the file can be opened
  if (!file.is_open()) {
    std::cerr << ("ERORR: Could not open file word bank.csv");
   return;
  };

  std::string my_words; // temporary storage for each line

  // Loop to read all words line by line from the file
  while (std::getline(file, my_words) ) {

    // Trim all whitespace characters from the word
    my_words.erase(std::remove_if(my_words.begin(), my_words.end(),::isspace), my_words.end());

    // Convert all characters in the word to lowercase
    for (int i = 0; i<5; i++) {
      my_words[i] = std::tolower(my_words[i]);
    }

    //Add the processed word to the set
    wordle_solution_words.insert(my_words);
  }
}

/**
 * @brief Loads the valid guesses for the Wordle game.
 *
 * Reads each word from the file `../data/valid-words.csv`, converts it to
 * lowercase, trims whitespace, and stores it in the `wordle_valid_guesses` set.
 */
void Wordle::loadWordleValidGuesses() {
  std::ifstream valid_words("../data/valid-words.csv");

  // Check if the file can be opened
  if (!valid_words.is_open()) {
    throw  std::runtime_error("ERORR: Could not open valid-words.csv");
    return;
  }
  std::string my_words;

  // Loop to read all words line by line from the file
  while (getline(valid_words, my_words) ) {

    // Trim all whitespace characters from the word
    my_words.erase(std::remove_if(my_words.begin(), my_words.end(),::isspace), my_words.end());

    // Convert all characters in the word to lowercase
    for (int i = 0; i<5; i++) {
      my_words[i] = std::tolower(my_words[i]);
    }

    //Add the processed word to the set of valid guesses
    wordle_valid_guesses.insert(my_words);
  }
}

/**
 * @brief Selects the solution word based on the provided seed.
 *
 * Uses the seed to determine the solution word from the set of solution words.
 * Also identifies letters with multiple occurrences in the solution word.
 *
 * @param seed An integer used to select the solution word.
 */
void Wordle::getWordleSolutionWord(const int seed) {

  // Convert the unordered_set to a vector to access words by index
  std::vector<std::string> words(wordle_solution_words.begin(), wordle_solution_words.end());

  int new_seed = seed % words.size();

  // Assign the word at the given seed index to the class member 'solution'
  this->solution = words[new_seed];
  identifyRepeatedLetters(solution);
}

/**
 * @brief Identifies letters with multiple occurrences in the solution word.
 *
 * Scans the solution word and adds any letter that appears more than once
 * to the `letters_with_multiple_occurrences` set.
 *
 * @param solution The solution word to analyze.
 */
void Wordle::identifyRepeatedLetters(std::string solution) {
  // Check if this variable is empty
  letters_with_multiple_occurrences.clear();
  std::unordered_set<char> letters;
  
  for (char ch : solution) {
    if (letters.count(ch) == 0) {
      // First time seeing this letter
      letters.insert(ch);
    } else {
      // Letter already seen before → repeated
      letters_with_multiple_occurrences.insert(ch);
    }
  }

}