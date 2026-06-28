//
// Created by Linus Reuter on 13.06.24.
//

#ifndef GAME_H
#define GAME_H
#include <array>
#include <iostream>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include "Checker.h"
#include "GameExceptions.h"

#include "Wordle.h"


class Game
{
public:
    Game(int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle);
    virtual bool guessLimitReached();
    virtual std::array<int, 5> enterWord(std::string word) = 0;
    virtual int usedGuesses();
    virtual int guessLimit();
    virtual bool won();
    void printWrongLetters() const;
    void addWrongLetter(char letter);
    void printWordleSolution() const;
    // destructors
    virtual ~Game() = default;

  //own function
    virtual std::string Checkword(std::string word) const;

protected:
    int m_guessLimit; // "m_" marks member variables of the class
    int m_guesses = 0;
    bool m_won = false;
    std::unique_ptr<Checker> m_checker;
    std::unique_ptr<Wordle> m_wordle;
    std::set<char> wrong_letters;
};

inline Game::Game(const int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle) :
    m_guessLimit(guessLimit), m_checker(std::move(checker)), m_wordle(std::move(wordle))
{
}


#endif //GAME_H
