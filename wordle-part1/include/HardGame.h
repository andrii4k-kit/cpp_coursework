//
// Created by Linus Reuter on 13.06.24.
//

#ifndef HARDGAME_H
#define HARDGAME_H
#include "Game.h"
#include <array>
#include <stdexcept>
#include "Wordle.h"


class HardGame final : public Game
{
public:
    HardGame(int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle);

    std::array<int, 5> enterWord(std::string word) override;

    // destructors
    ~HardGame() override = default;

private:
    std::array<int, 5> lastRes = {0, 0, 0, 0, 0}; // array with result from previous round
    std::string lastGuess = "aaaaa"; // last guess
};

inline HardGame::HardGame(const int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle) :
    Game(guessLimit, std::move(checker), std::move(wordle))
{
}


#endif //HARDGAME_H
