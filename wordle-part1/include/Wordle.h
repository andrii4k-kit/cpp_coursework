//
// Created by me3975 on 27.02.2025.
//

#ifndef WORDLE_H
#define WORDLE_H

#include <string>
#include <unordered_set>
#include <iostream>
#include <fstream>
#include <iterator>
#include <stdexcept>

class Wordle
{
public:
    explicit Wordle(int seed);
    std::unordered_set<std::string> wordle_solution_words;
    std::unordered_set<std::string> wordle_valid_guesses;
    std::string solution;
    std::unordered_set<char> letters_with_multiple_occurrences;
    ~Wordle() = default;

protected:
    void getWordleSolutionWord(int seed);
    void loadWordleSolutionWords();
    void loadWordleValidGuesses();
    void identifyRepeatedLetters(const std::string solution);
};


#endif //WORDLE_H
