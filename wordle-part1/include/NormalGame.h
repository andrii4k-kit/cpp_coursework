//
// Created by Linus Reuter on 13.06.24.
//

#ifndef NORMALGAME_H
#define NORMALGAME_H
#include "Game.h"
#include <stdexcept>

class NormalGame : public Game {
public:
    NormalGame(int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle);

    std::array<int, 5> enterWord(std::string word) override;

    // destructors
    ~NormalGame() override = default;
};

inline NormalGame::NormalGame(const int guessLimit, std::unique_ptr<Checker> checker, std::unique_ptr<Wordle> wordle) :
    Game(guessLimit, std::move(checker), std::move(wordle))
{
}

#endif //NORMALGAME_H
