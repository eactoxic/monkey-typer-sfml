#include <SFML/Graphics.hpp>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <ctime>
#include <iostream>
#include <optional>

sf::Font font;
sf::Font gameGenericFont;

const std::string assetsPath = "assets/";

struct Word {
    std::string text;
    sf::Text drawable;
    float x, y;
    Word() : drawable(gameGenericFont, "", 0) {}
};

std::vector<std::string> loadWordsFromFile(const std::string& filename) {
    std::ifstream file(assetsPath + filename);
    std::vector<std::string> words;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string word;
        while (iss >> word) {
            words.push_back(word);
        }
    }
    return words;
}

std::vector<std::string> fontFiles = {
    "arial.ttf",
    "MariaLite.ttf",
    "BerlynaDemo-Pp8r.ttf",
    "BerlynaDemo-LenZ.ttf",
    "CookieCrisp.ttf",
    "BabyPlums-rv2gL.ttf"
};
int currentFontIndex = 0;
float spawnInterval = 2.0f;
float speed = 100.0f;
unsigned int fontSize = 24;
int maxMisses = 3;
int misses = 0;
int score = 0;

void loadFont(int index) {
    if (!font.openFromFile(assetsPath + fontFiles[index])) {
        std::cerr << "Failed to load font: " << assetsPath + fontFiles[index] << std::endl;
    }
}

bool showMenu(sf::RenderWindow& window) {
    loadFont(currentFontIndex);
    sf::Text title(gameGenericFont, "Monkey Typer - Settings", 32);
    title.setPosition({200, 50});
    title.setFillColor(sf::Color::Yellow);

    sf::Text fontLabel(gameGenericFont, "Font: [F] to cycle - Current: " + fontFiles[currentFontIndex], 20);
    fontLabel.setPosition({100, 150});
    fontLabel.setFillColor(sf::Color::White);

    sf::Text speedLabel(gameGenericFont, "Speed: [Up/Down] to adjust - Current: " + std::to_string((int)speed), 20);
    speedLabel.setPosition({100, 200});
    speedLabel.setFillColor(sf::Color::White);

    sf::Text sizeLabel(gameGenericFont, "Font Size: [PgUp/PgDn] - Current: " + std::to_string(fontSize), 20);
    sizeLabel.setPosition({100, 250});
    sizeLabel.setFillColor(sf::Color::White);

    sf::Text retryLabel(gameGenericFont, "Max Misses Allowed: [Left/Right Arrow] - Current: " + std::to_string(maxMisses), 20);
    retryLabel.setPosition({100, 300});
    retryLabel.setFillColor(sf::Color::White);

    sf::Text startPrompt(gameGenericFont, "Press [Enter] to Start Game", 24);
    startPrompt.setPosition({220, 400});
    startPrompt.setFillColor(sf::Color::Green);

    while (window.isOpen()) {
        std::optional<sf::Event> event;
        while ((event = window.pollEvent())) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode  == sf::Keyboard::Scancode::F) {
                    currentFontIndex = (currentFontIndex + 1) % fontFiles.size();
                    loadFont(currentFontIndex);
                    fontLabel.setString("Font: [F] to cycle - Current: " + fontFiles[currentFontIndex]);
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::Up) {
                    speed += 20;
                    speedLabel.setString("Speed: [Up/Down] to adjust - Current: " + std::to_string((int)speed));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::Down) {
                    if (speed > 20) speed -= 20;
                    speedLabel.setString("Speed: [Up/Down] to adjust - Current: " + std::to_string((int)speed));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::PageUp) {
                    fontSize += 2;
                    sizeLabel.setString("Font Size: [PgUp/PgDn] - Current: " + std::to_string(fontSize));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::PageDown) {
                    if (fontSize > 10) fontSize -= 2;
                    sizeLabel.setString("Font Size: [PgUp/PgDn] - Current: " + std::to_string(fontSize));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::Right) {
                    maxMisses++;
                    retryLabel.setString("Max Misses Allowed: [Left/Right Arrow] - Current: " + std::to_string(maxMisses));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::Left) {
                    if (maxMisses > 1) maxMisses--;
                    retryLabel.setString("Max Misses Allowed: [Left/Right Arrow] - Current: " + std::to_string(maxMisses));
                } else if (keyPressed->scancode  == sf::Keyboard::Scancode::Enter) {
                    return true;
                }
            }
        }
        window.clear();
        window.draw(title);
        window.draw(fontLabel);
        window.draw(speedLabel);
        window.draw(sizeLabel);
        window.draw(retryLabel);
        window.draw(startPrompt);
        window.display();
    }
    return false;
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    sf::RenderWindow window(sf::VideoMode({900, 700}), "Monkey Typer");
    window.setFramerateLimit(60);

    gameGenericFont.openFromFile(assetsPath + "arial.ttf");

    if (!showMenu(window)) return 0;

    loadFont(currentFontIndex);
    std::vector<std::string> wordList = loadWordsFromFile("words.txt");
    std::vector<Word> activeWords;

    sf::Clock wordSpawnClock;
    std::string currentInput;
    bool gameOver = false;
    misses = 0;
    score = 0;

    while (window.isOpen()) {
        std::optional<sf::Event> event;
        while ((event = window.pollEvent())) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (!gameOver) {
                if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (textEntered->unicode == '\b' && !currentInput.empty()) {
                        currentInput.pop_back();
                    } else if (textEntered->unicode >= 32 && textEntered->unicode < 128) {
                        currentInput += static_cast<char>(textEntered->unicode);
                    }
                }
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::R && gameOver) {
                    activeWords.clear();
                    currentInput.clear();
                    gameOver = false;
                    wordSpawnClock.restart();
                    misses = 0;
                    score = 0;
                }
            }
        }

        if (!gameOver && wordSpawnClock.getElapsedTime().asSeconds() >= spawnInterval) {
            std::string newWordText = "";
            while (true) {
                newWordText = wordList[rand() % wordList.size()];
                bool found = false;
                for (const auto& active : activeWords) {
                    if (active.text == newWordText) {
                        found = true;
                        break;
                    }
                }
                if (!found) break;
            }

            Word word;
            word.text = newWordText;
            word.x = 0;
            word.y = static_cast<float>(rand() % 550);
            word.drawable.setFont(font);
            word.drawable.setCharacterSize(fontSize);
            word.drawable.setString(word.text);
            word.drawable.setPosition({word.x, word.y});
            activeWords.push_back(word);
            wordSpawnClock.restart();
        }

        for (auto& word : activeWords) {
            word.x += speed * 1.0f / 60.0f;
            word.drawable.setPosition({word.x, word.y});
        }

        for (auto it = activeWords.begin(); it != activeWords.end();) {
            if (currentInput == it->text) {
                score++;
                it = activeWords.erase(it);
                currentInput.clear();
            } else {
                ++it;
            }
        }

        for (auto it = activeWords.begin(); it != activeWords.end();) {
            if (it->x > 800) {
                it = activeWords.erase(it);
                misses++;
                if (misses >= maxMisses) gameOver = true;
            } else {
                ++it;
            }
        }

        window.clear();

        for (auto& word : activeWords) {
            word.drawable.setFont(font);
            word.drawable.setCharacterSize(fontSize);

            if (!currentInput.empty() && word.text.substr(0, currentInput.size()) == currentInput) {
                word.drawable.setFillColor(sf::Color::Green);
            } else {
                word.drawable.setFillColor(sf::Color::White);
            }

            window.draw(word.drawable);
        }

        sf::Text inputDisplay(gameGenericFont, currentInput, 28);
        inputDisplay.setPosition({10, 560});
        inputDisplay.setFillColor(sf::Color::Cyan);
        window.draw(inputDisplay);

        sf::Text scoreDisplay(gameGenericFont, "Score: " + std::to_string(score), 20);
        scoreDisplay.setPosition({650, 10});
        scoreDisplay.setFillColor(sf::Color::Yellow);
        window.draw(scoreDisplay);

        sf::Text missesDisplay(gameGenericFont, "Remaining Misses: " + std::to_string(std::max(0, maxMisses - misses)), 20);
        missesDisplay.setPosition({350, 10});
        missesDisplay.setFillColor(sf::Color::Yellow);
        window.draw(missesDisplay);

        if (gameOver) {
            window.clear();
            sf::Text over(gameGenericFont, "Game Over! Press R to Restart", 36);
            over.setFillColor(sf::Color::Red);
            over.setPosition({180, 250});
            window.draw(over);
        }

        window.display();
    }

    return 0;
}
