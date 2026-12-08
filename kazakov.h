#ifndef KAZAKOV_H
#define KAZAKOV_H

#include "dialog_1.h"
#include "dialog_2_mode.h"
#include "dialog_3_parametr.h"
#include <QMainWindow>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QLabel>
#include <QFile>
#include <QWidget>
#include <QApplication>
#include <QVBoxLayout>
#include <QTimer>
#include <QPainter>
#include <QTextStream>
#include <QKeyEvent>
#include <QPixmap>
#include <QFileDialog>
#include <QMouseEvent>
#include <QToolTip>
#include <QPdfWriter>
#include <QDir>

class Kazakov : public QMainWindow
{
    Q_OBJECT

public:
    Kazakov(QWidget *parent = nullptr);
    ~Kazakov();
    void updateAnimashka();
    void paintEvent(QPaintEvent *event);
    void leaveEvent(QEvent *event);
    void keyPressEvent(QKeyEvent *event);
    void mousePressEvent(QMouseEvent *event);
    QString getInfoModeANDParametr(int mouseX, int mouseY)const;
    void startProcess();

    void setDavlenie(double);
    void setTemperatura(double);
    void setDlina(double);
    void setTime(double);
    void setEnergy(double);
    void setMode(int);
    void setName(QString);


private:
    QPixmap zakachka;
    QPixmap dobicha;
    QTimer *animashka;
    QVBoxLayout * mainlayout4;
    QMenuBar * menu1bar;
    QMenu * menu1;
    QMenu * menu2;
    QMenu * menu3;
    QMenu * menu4;
    double davlenie;
    double temperatura;
    double dlina;
    double time;
    double energy;
    double zone1;
    double zone2;
    double zone3;
    double zone4;
    double zone5;
    double zone6;
    double zone7;
    bool isProcess;
    int speedFront;
    int mode;
    bool isMouseOverArea = false;
    QString name;
    double timeLeft;
    bool isFinished;


public slots:
    void slotSpravka();
    void slotSaveTxt();
    void slotSavePDFPNG();
    void slotMode();
    void slotParametr();


};
#endif // KAZAKOV_H
