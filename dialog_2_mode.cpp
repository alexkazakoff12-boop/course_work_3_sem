#include "dialog_2_mode.h"

Dialog_2::Dialog_2(QWidget* parent) : QDialog(parent), info_mode(0){
    setWindowTitle("Выбор Режима");
    mainlayot2 = new QVBoxLayout(this);

    QString forlabel21 = "Выберите режим: ";

    label21 = new QLabel(forlabel21);
    mode1 = new QRadioButton("Низкая энергия взаимодействия");
    mode2 = new QRadioButton("Высокая энергия взаимодействия");
    mode1->setChecked(true);
    apply1 = new QPushButton("Apply", this);

    mainlayot2->addWidget(label21);
    mainlayot2->addWidget(mode1);
    mainlayot2->addWidget(mode2);
    mainlayot2->addWidget(apply1);

    connect(apply1, &QPushButton::clicked,this, &Dialog_2::on_apply);
}
Dialog_2::~Dialog_2(){
    delete mode1;
    delete mode2;
    delete label21;
    delete apply1;
    delete mainlayot2;
}
void Dialog_2::on_apply(){
    if(mode1->isChecked())
    {
        info_mode = 1;
    }
    else if(mode2->isChecked())
    {
        info_mode = 2;
    }
    accept();
}
