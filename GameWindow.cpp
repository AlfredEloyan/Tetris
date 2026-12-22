#include "GameWindow.h"
#include <QKeyEvent>
#include <QPainter>

static const QColor colors[] = {
    "#1d2741", "#50dfcf", "#ffcd62", "#b893ff", "#58afff", "#fa9279", "#9edb78", "#f581b9"
};

GameWindow::GameWindow()
{
    setWindowTitle("Tetris");
    setFixedSize(Game::Columns * CellSize, Game::Rows * CellSize + HeaderHeight);
    setFocusPolicy(Qt::StrongFocus);
    record = settings.value("record", 0).toInt();

    setStyleSheet(R"(
        QPushButton {
            background: #202c49; color: white; border: 2px solid #344566;
            border-radius: 10px; font-size: 16px; font-weight: bold;
        }
        QPushButton:hover { background: #304269; }
        QPushButton#play, QPushButton:checked {
            background: #50dfcf; color: #10162a; border-color: #50dfcf;
        }
        QPushButton#play:hover, QPushButton:checked:hover { background: #83f2e5; }
        QPushButton:focus { border-color: #ffcd62; }
        QPushButton:pressed { background: #436286; }
    )");

    playButton = makeButton("Play", 236);
    playButton->setObjectName("play");
    difficultyButton = makeButton("Choose Difficulty", 304);
    backButton = makeButton("Back", 384);

    connect(playButton, &QPushButton::clicked, this, &GameWindow::startGame);
    connect(difficultyButton, &QPushButton::clicked, this, [this] {
        setScreen(Screen::Difficulty);
    });
    connect(backButton, &QPushButton::clicked, this, [this] {
        setScreen(Screen::Menu);
    });

    for (int i = 0; i < int(levelButtons.size()); ++i) {
        QString text = QString("%1     %2 ms").arg(levels[i].name).arg(levels[i].intervalMs);
        levelButtons[i] = makeButton(text, 176 + i * 64);
        levelButtons[i]->setCheckable(true);
        connect(levelButtons[i], &QPushButton::clicked, this, [this, i] {
            difficulty = i;
            setScreen(Screen::Menu);
        });
    }

    setTabOrder(levelButtons.back(), backButton);
    timer.setTimerType(Qt::PreciseTimer);
    connect(&timer, &QTimer::timeout, this, [this] {
        game.stepDown();
        refresh();
    });
    setScreen(Screen::Menu);
}

QPushButton* GameWindow::makeButton(const QString& text, int top)
{
    auto* button = new QPushButton(text, this);
    button->setGeometry(38, top, width() - 76, 54);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

void GameWindow::setScreen(Screen next)
{
    timer.stop();
    screen = next;
    playButton->setVisible(screen == Screen::Menu);
    difficultyButton->setVisible(screen == Screen::Menu);
    backButton->setVisible(screen == Screen::Difficulty);
    for (int i = 0; i < int(levelButtons.size()); ++i) {
        levelButtons[i]->setChecked(i == difficulty);
        levelButtons[i]->setVisible(screen == Screen::Difficulty);
    }
    if (screen == Screen::Menu) playButton->setFocus();
    if (screen == Screen::Difficulty) levelButtons[difficulty]->setFocus();
    if (screen == Screen::Playing) setFocus();
    update();
}

void GameWindow::startGame()
{
    game.restart();
    setScreen(Screen::Playing);
    timer.start(levels[difficulty].intervalMs);
}

void GameWindow::drawMenu(QPainter& painter)
{
    auto label = [&](int y, int size, const QColor& color, const QString& text, bool bold) {
        QFont font = painter.font();
        font.setPixelSize(size);
        font.setBold(bold);
        painter.setFont(font);
        painter.setPen(color);
        painter.drawText(0, y, width(), size + 18, Qt::AlignCenter, text);
    };

    if (screen == Screen::Menu) {
        label(32, 15, colors[2], QString("Record  %1").arg(record), true);
        label(84, 56, Qt::white, "Tetris", true);
        const Level& level = levels[difficulty];
        label(158, 15, "#c0cce2", QString("%1   /   %2 ms per row")
              .arg(level.name).arg(level.intervalMs), false);
    } else {
        label(47, 34, Qt::white, "Difficulty", true);
        label(102, 15, "#c0cce2", "Time to fall one row", false);
    }

    const int pattern[4][12] = {
        {4,0,0,0,0,0,0,0,0,0,0,1},
        {4,0,0,0,0,0,0,0,0,2,2,1},
        {4,4,0,3,0,0,0,6,6,2,2,1},
        {5,5,3,3,3,0,6,6,7,7,0,1}
    };
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 12; ++x) {
            if (pattern[y][x] == 0) continue;
            painter.fillRect(x * CellSize + 1, height() - (4 - y) * CellSize + 1,
                             CellSize - 2, CellSize - 2, colors[pattern[y][x]]);
        }
    }
}

void GameWindow::refresh()
{
    if (game.score() > record) {
        record = game.score();
        settings.setValue("record", record);
        settings.sync();
    }
    if (game.isOver()) timer.stop();
    update();
}

void GameWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        setScreen(Screen::Menu);
        return;
    }
    if (screen != Screen::Playing) {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            if (auto* button = qobject_cast<QPushButton*>(focusWidget())) button->click();
        } else {
            QWidget::keyPressEvent(event);
        }
        return;
    }

    switch (event->key()) {
    case Qt::Key_Left:
        game.move(-1);
        break;
    case Qt::Key_Right:
        game.move(1);
        break;
    case Qt::Key_Up:
        game.rotate();
        break;
    case Qt::Key_Down:
        game.stepDown();
        break;
    case Qt::Key_Space:
        if (!event->isAutoRepeat()) game.hardDrop();
        break;
    case Qt::Key_R:
        startGame();
        return;
    default:
        QWidget::keyPressEvent(event);
        return;
    }
    refresh();
}

void GameWindow::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#10162a"));

    if (screen != Screen::Playing) {
        drawMenu(painter);
        return;
    }

    QFont font = painter.font();
    font.setBold(true);
    font.setPixelSize(16);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(12, 0, width() / 2 - 12, 32, Qt::AlignLeft | Qt::AlignVCenter,
                     QString("Score  %1").arg(game.score()));
    painter.setPen(QColor("#ffcd62"));
    painter.drawText(width() / 2, 0, width() / 2 - 12, 32, Qt::AlignRight | Qt::AlignVCenter,
                     QString("Record  %1").arg(record));

    font.setPixelSize(13);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(game.isOver() ? QColor("#ff9890") : QColor("#b6c5e2"));
    QString status = game.isOver() ? "Game over" : levels[difficulty].name;
    QString hint = status + "     R  Restart     Esc  Menu";
    painter.drawText(0, 30, width(), 22, Qt::AlignCenter, hint);

    auto drawCell = [&](int x, int y, int color) {
        int left = x * CellSize + 1;
        int top = HeaderHeight + y * CellSize + 1;
        painter.fillRect(left, top, CellSize - 2, CellSize - 2, colors[color]);
    };

    for (int y = 0; y < Game::Rows; ++y) {
        for (int x = 0; x < Game::Columns; ++x) {
            drawCell(x, y, game.cell(x, y));
        }
    }

    if (!game.isOver()) {
        const Piece& piece = game.activePiece();
        for (Block block : piece.blocks) {
            drawCell(piece.x + block.x, piece.y + block.y, piece.shape);
        }
    }
}
