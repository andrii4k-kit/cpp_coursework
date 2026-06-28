#include "../include/WordleGame.h"
#include "../include/WordleSolver.h"
#include "../include/FeedbackStrategy.h"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <ostream>
#include <algorithm>
#include <random>
#include <memory>

int main() {
    try {
        auto feedbackStrategy = std::make_unique<FeedbackStrategy>();

        std::unique_ptr<WordleGame> game = std::make_unique<WordleGame>("../data/word-bank.csv");
        int maxTries = game->getMaxTries();
        std::string secret = game->getSecret();
        const auto solver = std::make_unique<WordleSolver>(std::move(game));

        std::cout << "[INFO] Start Wordle-Solver..." << std::endl;
        for (int i = 0; i < maxTries; ++i) {
            std::string guess = solver->nextGuess();
            std::vector<Feedback> feedback;
            std::cout << "Attempt " + std::to_string(i + 1) + ": " + guess << std::endl;

            try {
                feedback = solver->feedbackPattern(guess, secret);
            } catch (const std::invalid_argument& e) {
                std::cout << "Invalid Argument - Abort!" + std::string(e.what()) << std::endl;
                break;
            } catch (const std::exception& e) {
                std::cout << "Exception - Abort! " + std::string(e.what()) << std::endl;
                break;
            }

            std::string fb;
            for (auto f : feedback) {
                if (f == Feedback::Correct) fb += "=";
                else if (f == Feedback::Present) fb += "-";
                else if (f == Feedback::Absent) fb += ".";
                else fb += "?";
            }
            std::cout << "Feedback: " + fb << std::endl;
            if (std::all_of(feedback.begin(), feedback.end(), [](Feedback f) { return f == Feedback::Correct; })) {
                std::cout << "[INFO] Won in " + std::to_string(i + 1) + " attempts! The solution was: " + secret << std::endl;
                break;
            }
            solver->updatePossibleWords(guess, feedback);
            if (i == maxTries - 1 || guess.empty()) {
                std:: cout << "[INFO] You lost the game! The solution was: " + secret << std::endl;
                break;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        return 2;
    }
    return 0;
}
