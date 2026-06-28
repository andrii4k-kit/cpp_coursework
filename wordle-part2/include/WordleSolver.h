#pragma once
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>
#include "FeedbackStrategy.h"
#include "WordleGame.h"

class WordleSolver {

public:
    std::vector<std::string> possibleWords = {};
    std::vector<std::string> allWords = {};
    std::unordered_set<char> absentLetters = {};
    std::unique_ptr<FeedbackStrategy> m_feedbackStrategy;
    explicit WordleSolver(std::unique_ptr<WordleGame> m_game);
    std::string nextGuess();
    void updatePossibleWords(const std::string& guess,
                             const std::vector<Feedback>& feedback);
    void addAbsentLetters(const std::string& guess,
                          const std::vector<Feedback>& feedback);

    const std::unordered_set<char>& getAbsentLetters() const { return absentLetters; }

    std::vector<Feedback> feedbackPattern(const std::string& guess, const std::string& solution) const;
    double calculateEntropy(const std::string& guess, const std::vector<std::string>& possibleWords) const;

private:
    static std::string feedbackToString(const std::vector<Feedback>& feedback);
    void printGuessingInfo() const;
    static void printEntropyResults(
        const std::vector<std::pair<std::string, double>>& entropyResults);
    static void printBestGuess(const std::string& guess);
    static void printErrorNoMaximumEntropy();
};
