#ifndef DIALOG_2_MODE_H
#define DIALOG_2_MODE_H
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout> //вертикал
#include <QMessageBox>
#include <QRadioButton>

class Dialog_2: public QDialog{
    Q_OBJECT

public:
    Dialog_2(QWidget* parent = nullptr);
    ~Dialog_2();
    int getterMode() {return info_mode;}

private:
    QLabel * label21;
    QRadioButton * mode1;
    QRadioButton * mode2;
    QPushButton * apply1;
    QVBoxLayout * mainlayot2;
    int info_mode; //режим 2 = 2.  режим 1 = 1

public slots:
    void on_apply();

signals:
    void  modeinformation(int info_mode);
};

#endif // DIALOG_2_MODE_H
