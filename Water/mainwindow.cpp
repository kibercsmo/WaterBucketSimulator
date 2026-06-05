#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QVector>

struct Expense {
    QString date;
    QString category;
    QString description;
    double amount;
};

class LiquidLevelWidget : public QWidget {
    Q_OBJECT
private:
    double level;

public:
    explicit LiquidLevelWidget(QWidget *parent = nullptr);
    void setLevel(double value);

protected:
    void paintEvent(QPaintEvent *event) override;
};

class MainWindow : public QWidget {
    Q_OBJECT
private:
    QTableWidget *table;
    QComboBox *categoryCombo;
    QLineEdit *descriptionEdit;
    QDoubleSpinBox *amountSpin;
    QPushButton *addBtn;
    QPushButton *deleteBtn;
    QComboBox *filterCombo;
    QLabel *totalLabel;
    QLabel *budgetLabel;
    QLabel *remainLabel;
    QVector<QProgressBar*> dbars;

    QVector<Expense> expenses;
    double budget = 10000.0;

    void setupUI();
    void refreshTable();
    void updateSummary();

public:
    explicit MainWindow(QWidget *parent = nullptr);

public slots:
    void addExpense();
    void deleteSelected();
    void filterByCategory(const QString &category);
    void showDialog(int row);
};

#endif // MAINWINDOW_H