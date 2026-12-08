#include "kazakov.h"
#include "dialog_1.h"
#include "dialog_2_mode.h"
#include "dialog_3_parametr.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Dialog_1 d1;
    if (d1.exec() != QDialog::Accepted) {
        return 0;
    }
    Dialog_2 d2;
    if (d2.exec() != QDialog::Accepted) {
        return 0;
    }
    int mode = d2.getterMode();

    Dialog_3 d3(mode);
    if (d3.exec() != QDialog::Accepted) {
        return 0;
    }
    Kazakov mainWindow;
    QString userName = d1.getterLastName() + " " + d1.getterFirstname();
    mainWindow.setName(userName);
    mainWindow.setMode(mode);
    mainWindow.setDlina(d3.getterDlina() / 200.0);
    mainWindow.setDavlenie(d3.getterDavlenie());
    mainWindow.setTemperatura(d3.getterTemperatura());
    mainWindow.setTime(d3.getterTime());
    mainWindow.setEnergy(d3.getterEnergy());
    mainWindow.startProcess();
    mainWindow.show();

    return a.exec();
}
