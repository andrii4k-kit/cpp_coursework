//
// Created by Marcel Auer on 03.03.2025.
//

#ifndef EASYGAME_H
#define EASYGAME_H
#include "Game.h"
#include <stdexcept>


class EasyGame final : public Game
{
public:
    EasyGame(int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle);

    std::array<int, 5> enterWord(std::string word) override;

    // destructors
    ~EasyGame() override = default;
};

inline EasyGame::EasyGame(const int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle) :
    Game(guessLimit, std::move(checker), std::move(wordle))
{
}

#endif //EASYGAME_H
