#include "score.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <utility>

namespace nd {

namespace {

int parseHighScore(const std::string& content) {
    const std::string key = "\"highScore\"";
    auto keyPos = content.find(key);
    if (keyPos == std::string::npos) return 0;

    auto colon = content.find(':', keyPos + key.size());
    if (colon == std::string::npos) return 0;

    std::size_t i = colon + 1;
    while (i < content.size() && std::isspace(static_cast<unsigned char>(content[i]))) ++i;

    bool hasDigit = false;
    long value = 0;
    while (i < content.size() && std::isdigit(static_cast<unsigned char>(content[i]))) {
        value = value * 10 + (content[i] - '0');
        hasDigit = true;
        ++i;
    }

    if (!hasDigit || value < 0) return 0;
    return static_cast<int>(value);
}

} // anonymous namespace

ScoreManager::ScoreManager(std::string path) : path_(std::move(path)) {
    load();
}

void ScoreManager::load() {
    std::ifstream file(path_);
    if (!file) {
        highScore_ = 0;
        return;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    highScore_ = parseHighScore(buffer.str());
}

void ScoreManager::save() const {
    std::ofstream file(path_);
    if (!file) return;
    file << "{\n  \"highScore\": " << highScore_ << "\n}\n";
}

void ScoreManager::submit(int score) {
    if (score > highScore_) {
        highScore_ = score;
        save();
    }
}

int ScoreManager::highScore() const {
    return highScore_;
}

} // namespace nd
