#pragma once

#include <string>

namespace nd {

class ScoreManager {
public:
    explicit ScoreManager(std::string path = "scores.json");
    void load();
    void save() const;
    void submit(int score);
    int highScore() const;

private:
    std::string path_;
    int highScore_ = 0;
};

} // namespace nd
