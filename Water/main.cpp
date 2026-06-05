#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QProgressBar>
#include <QPushButton>
#include <QLCDNumber>
#include <QTimer>
#include <QPainter>
#include <QLinearGradient>

class LiquidLevelWidget : public QWidget {
private:
    double level; // 0-100
    QColor liquidColor;

public:
    LiquidLevelWidget(QWidget *parent = nullptr) : QWidget(parent), level(0) {
        setMinimumSize(200, 300);
        setMaximumSize(200, 400);
        liquidColor = QColor(52, 152, 219); // Синий
    }

    void setLevel(double value) {
        level = qBound(0.0, value, 100.0);
        update(); // Перерисовываем
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        Q_UNUSED(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        int width = this->width();
        int height = this->height();

        // Рисуем фон резервуара (серый контур)
        int tankWidth = width - 40;
        int tankHeight = height - 60;
        int tankX = 20;
        int tankY = 30;

        // Закруглённый прямоугольник для резервуара
        painter.setBrush(QBrush(QColor(240, 240, 240)));
        painter.setPen(QPen(QColor(100, 100, 100), 3));
        painter.drawRoundedRect(tankX, tankY, tankWidth, tankHeight, 15, 15);

        // Рисуем жидкость
        int liquidHeight = static_cast<int>((level / 100.0) * tankHeight);
        if (liquidHeight > 0) {
            QRect liquidRect(tankX, tankY + tankHeight - liquidHeight,
                             tankWidth, liquidHeight);

            // Градиент для объёма
            QLinearGradient gradient(0, liquidRect.top(), 0, liquidRect.bottom());

            if (level > 90) {
                gradient.setColorAt(0, QColor(231, 76, 60));     // Красный
                gradient.setColorAt(1, QColor(192, 57, 43));
            } else if (level > 80) {
                gradient.setColorAt(0, QColor(243, 156, 18));    // Оранжевый
                gradient.setColorAt(1, QColor(211, 120, 10));
            } else {
                gradient.setColorAt(0, QColor(104, 240, 16));     // Зеленый
                gradient.setColorAt(1, QColor(87, 222, 9));
            }

            painter.setBrush(gradient);
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(liquidRect, 10, 10);
        }
    }
};

int main(int argc, char *argv[]) {
 QApplication app(argc, argv);
 QWidget window;
 window.setWindowTitle("Пульт управления резервуаром");
 window.resize(600, 400);

 // === Создаём виджеты ===
 QLabel *titleLabel = new QLabel("РЕЗЕРВУАР A-1");
 titleLabel->setAlignment(Qt::AlignCenter);
 titleLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

 QLabel *statusLabel = new QLabel("Статус: НОРМА");
 statusLabel->setAlignment(Qt::AlignCenter);
 statusLabel->setStyleSheet("font-size: 14px; padding: 6px;background-color: #27ae60; color: white;border-radius: 4px;");

 QLabel *sliderLabel = new QLabel("Клапан подачи:");
 QSlider *inputSlider = new QSlider(Qt::Horizontal);
 inputSlider->setRange(0, 100);
 inputSlider->setValue(0);
 QLabel *levelLabel = new QLabel("Уровень:");
 QProgressBar *levelBar = new QProgressBar();
 levelBar->setRange(0, 100);
 levelBar->setValue(0);
 QLCDNumber *lcdDisplay = new QLCDNumber();
 lcdDisplay->setDigitCount(4);
 lcdDisplay->setMinimumHeight(60);
 QPushButton *drainBtn = new QPushButton("Сброс (слив)");
 QPushButton *resetBtn = new QPushButton("Аварийный сброс");
 resetBtn->setStyleSheet("background-color: #e74c3c; color: white;font-weight: bold; padding: 8px;");

 QWidget tank;

 LiquidLevelWidget *liquidWidget = new LiquidLevelWidget();

 // === Компоновка ===

 QVBoxLayout *mainLayout = new QVBoxLayout();

 mainLayout->addWidget(liquidWidget);

 mainLayout->addWidget(titleLabel);
 QHBoxLayout *sliderRow = new QHBoxLayout();
 sliderRow->addWidget(sliderLabel);
 sliderRow->addWidget(inputSlider);
 mainLayout->addLayout(sliderRow);
 QHBoxLayout *levelRow = new QHBoxLayout();
 levelRow->addWidget(levelLabel);
 levelRow->addWidget(levelBar);
 mainLayout->addLayout(levelRow);
 mainLayout->addWidget(lcdDisplay);
 QHBoxLayout *btnRow = new QHBoxLayout();
 btnRow->addWidget(drainBtn);
 btnRow->addWidget(resetBtn);
 mainLayout->addLayout(btnRow);
 window.setLayout(mainLayout);

 double currentLevel = 0.0;
 QTimer *simTimer = new QTimer(&window);
 simTimer->setInterval(50); // сколько мс

 // Сброс
 QObject::connect(drainBtn, &QPushButton::clicked, [=]() {
     inputSlider->setValue(0);
 });

 //Аварийный сброс
 QObject::connect(resetBtn, &QPushButton::clicked, [&]() {
     currentLevel = 0;
     inputSlider->setValue(0);
     levelBar->setValue(0);
     lcdDisplay->display(0);
 });

 //Симуляция набора
 QObject::connect(simTimer, &QTimer::timeout, [&]() {
     double inflow = inputSlider->value() * 0.3; // подача
     double leak = 1.0; // утечка
     currentLevel += (inflow - leak) * 0.1;
     if (currentLevel < 0) currentLevel = 0;
     if (currentLevel > 100) currentLevel = 100;
     levelBar->setValue(static_cast<int>(currentLevel));
     if (currentLevel > 90) {
         statusLabel->setText("!!! КРИТИЧЕСКИЙ УРОВЕНЬ !!!");
         statusLabel->setStyleSheet("font-size: 14px; padding: 6px;background-color: #e74c3c; color: white;font-weight: bold; border-radius: 4px;");
         levelBar->setStyleSheet(
             "QProgressBar::chunk { background-color: #e74c3c; }");
     } else if (currentLevel > 80) {
         statusLabel->setText("ВНИМАНИЕ: высокий уровень");
         statusLabel->setStyleSheet("font-size: 14px; padding: 6px;background-color: #f39c12; color: white;border-radius: 4px;");
         levelBar->setStyleSheet(
             "QProgressBar::chunk { background-color: #f39c12; }");
     } else {
         statusLabel->setText("Статус: НОРМА");
         statusLabel->setStyleSheet( "font-size: 14px; padding: 6px;background-color: #27ae60; color: white;border-radius: 4px;");
         levelBar->setStyleSheet("");
     }
    liquidWidget->setLevel(currentLevel);
    lcdDisplay->display(static_cast<int>(currentLevel));
 });
 simTimer->start();

 window.show();
 return app.exec();
}
