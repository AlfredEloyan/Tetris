#pragma once

#include "Game.h"
#include <QPushButton>
#include <QSettings>
#include <QTimer>
#include <QWidget>

class GameWindow : public QWidget {
public:
    GameWindow();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    static constexpr int CellSize = 28;
    static constexpr int HeaderHeight = 56;

    enum class Screen { Menu, Difficulty, Playing };
    Screen screen = Screen::Menu;

    struct Level {
        const char* name;
        int intervalMs;
    };
    static constexpr Level levels[] = {
        {"Easy", 800}, {"Medium", 500}, {"Hard", 250}
    };
    int difficulty = 1;

    QPushButton* playButton;
    QPushButton* difficultyButton;
    QPushButton* backButton;
    std::array<QPushButton*, 3> levelButtons{};

    Game game;
    QTimer timer;
    QSettings settings{"FallingBlocks", "Tetris"};
    int record = 0;

    QPushButton* makeButton(const QString& text, int top);
    void setScreen(Screen next);
    void startGame();
    void drawMenu(QPainter& painter);
    void refresh();
};
