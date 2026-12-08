#ifndef DIALOG_1_H
#define DIALOG_1_H
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QRegExpValidator>
#include <QRegExp>
#include <QHBoxLayout> //горизонт
#include <QVBoxLayout> //вертикал
#include <QMessageBox>


class Dialog_1 : public QDialog {
    Q_OBJECT

public:
    Dialog_1(QWidget* parent = nullptr);
    ~Dialog_1();
    QString getterFirstname(){return firstname;}
    QString getterLastName(){return lastname;}

private:
    QLabel * label11;
    QLabel * label12;
    QLabel * label13;
    QLineEdit * line11;
    QLineEdit * line12;
    QPushButton * okey1;
    QPushButton * cancel1;
    QVBoxLayout * mainlayot1;
    QHBoxLayout * gorintlayot1;
    QString lastname;
    QString firstname;

public slots:
    void on_accept();

signals:
    void  userinformation(QString lastname, QString firstname);
};

#endif // DIALOG_1_H
