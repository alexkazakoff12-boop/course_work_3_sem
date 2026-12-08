#include "dialog_3_parametr.h"
Dialog_3::Dialog_3(int mode, QWidget* parent) : QDialog(parent), for_mode(mode){
    setWindowTitle("Выбор параметров");
    QRegularExpression regExp1("^[0-9]*\\.?[0-9]+$");
    QRegularExpression regExp2("^[1-9][0-9]*(?:\\.[0-9]+)?$");
    QRegularExpression regExp3("^(?:[2-9][0-9]|1[0-9]{2}|200)(?:\\.[0-9]+)?$");
    QRegularExpressionValidator *validator1 = new  QRegularExpressionValidator(regExp1, this);
    QRegularExpressionValidator *validator2 = new  QRegularExpressionValidator(regExp2, this);
    QRegularExpressionValidator *validator3 = new  QRegularExpressionValidator(regExp3, this);
    mainLayout3 = new QVBoxLayout(this);
    gorizont1 = new QHBoxLayout(this);
    gorizont2 = new QHBoxLayout(this);
    gorizont3 = new QHBoxLayout(this);
    gorizont4 = new QHBoxLayout(this);
    label31 = new QLabel("Начальное давление (МПа): ");
    label32 = new QLabel("Начальная температура (K): ");
    label33 = new QLabel("Длина пласта (м): ");
    label34 = new QLabel("Время моделирования (сут): ");
    line31 = new QLineEdit();
    line32 = new QLineEdit();
    line33 = new QLineEdit();
    line34 = new QLineEdit();
    line31->setValidator(validator2);
    line32->setValidator(validator2);
    line33->setValidator(validator3);
    line34->setValidator(validator1);
    line31->setPlaceholderText("Давление");
    line32->setPlaceholderText("Температура");
    line33->setPlaceholderText("Длина пласта");
    line34->setPlaceholderText("Время");
    accept1 = new QPushButton("Accept",this);
    gorizont1->addWidget(label31);
    gorizont1->addWidget(line31);
    gorizont2->addWidget(label32);
    gorizont2->addWidget(line32);
    gorizont3->addWidget(label33);
    gorizont3->addWidget(line33);
    gorizont4->addWidget(label34);
    gorizont4->addWidget(line34);
    mainLayout3->addLayout(gorizont1);
    mainLayout3->addLayout(gorizont2);
    mainLayout3->addLayout(gorizont3);
    mainLayout3->addLayout(gorizont4);
    if (for_mode == 2){
        gorizont5 = new QHBoxLayout(this);
        label35 = new QLabel("Энергия активации реакции оксиления (кДж/моль):");
        line35 = new QLineEdit();
        line35->setValidator(validator2);
        line35->setPlaceholderText("Энергия");
        gorizont5->addWidget(label35);
        gorizont5->addWidget(line35);
        mainLayout3->addLayout(gorizont5);
    }
    mainLayout3->addWidget(accept1);
    connect(accept1, &QPushButton::clicked,this, &Dialog_3::on_dalee);
}
Dialog_3::~Dialog_3(){
    delete line31;
    delete line32;
    delete line33;
    delete line34;
    delete line35;
    delete label31;
    delete label32;
    delete label33;
    delete label34;
    delete label35;
    delete accept1;
    delete gorizont1;
    delete gorizont2;
    delete gorizont3;
    delete gorizont4;
    delete gorizont5;
    delete mainLayout3;
}
void Dialog_3::on_dalee(){
    if (for_mode == 2) {
        if (line31->text().isEmpty() || line32->text().isEmpty() || line33->text().isEmpty() || line34->text().isEmpty() || line35->text().isEmpty()){
            QMessageBox::warning(this, "Ошибка", "Все поля должны быть заполнены!");
            return;
        }
        else if (line35->text().toDouble() <= 102){
            QMessageBox::warning(this, "Ошибка", "Некорректные данные (Энергия >=102)");
            return;
        }
        else {

            QMessageBox::information(this, "Успешно!", "Пользуйтесь с удовольствием!");
            accept();
        }
    }
    else {
        if (line31->text().isEmpty() || line32->text().isEmpty() || line33->text().isEmpty() || line34->text().isEmpty()){
            QMessageBox::warning(this, "Ошибка", "Все поля должны быть заполнены!");
            return;
        }
        else {

            QMessageBox::information(this, "Успешно!", "Пользуйтесь с удовольствием!");
            accept();
        }
    }
}
double Dialog_3::getterDavlenie() const{
    return line31->text().toDouble();
}
double Dialog_3::getterTemperatura() const{
    return line32->text().toDouble();
}
double Dialog_3::getterDlina() const{
    return line33->text().toDouble();
}
double Dialog_3::getterTime() const{
    return line34->text().toDouble();
}
double Dialog_3::getterEnergy() const{
    if (for_mode == 2){
    return line35->text().toDouble();
    }
    else{
        return 101;
    }
}
