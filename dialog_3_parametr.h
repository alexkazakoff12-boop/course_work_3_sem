#ifndef DIALOG_3_PARAMETR_H
#define DIALOG_3_PARAMETR_H
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QHBoxLayout> //gorizont
#include <QVBoxLayout> //vertikal
#include <QMessageBox>
#include <QPushButton>

class Dialog_3 : public QDialog {
    Q_OBJECT

public:
    Dialog_3(int mode, QWidget* parent = nullptr);
    ~Dialog_3();
    double getterDavlenie() const;
    double getterTemperatura() const;
    double getterDlina() const;
    double getterTime() const;
    double getterEnergy() const;

private:
    QVBoxLayout* mainLayout3;
    QHBoxLayout* gorizont1;
    QHBoxLayout* gorizont2;
    QHBoxLayout* gorizont3;
    QHBoxLayout* gorizont4;
    QHBoxLayout* gorizont5 = nullptr;
    QLabel* label31;
    QLabel* label32;
    QLabel* label33;
    QLabel* label34;
    QLabel* label35 = nullptr;
    QLineEdit* line31;
    QLineEdit* line32;
    QLineEdit* line33;
    QLineEdit* line34;
    QLineEdit* line35 = nullptr;
    QPushButton* accept1;
    int for_mode;


public slots:
    void on_dalee();
signals:
    void info_parametr(double davlenie, double temperatura, double dlina, double time, double energy);
};

#endif // DIALOG_3_PARAMETR_H
