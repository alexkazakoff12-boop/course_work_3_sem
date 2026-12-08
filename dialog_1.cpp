#include "dialog_1.h"

Dialog_1::Dialog_1(QWidget* parent) : QDialog(parent){
    setWindowTitle("Сбор информации");
    QRegularExpression regExp("^[A-ZА-ЯЁ][a-zа-яё]*(?:-[A-ZА-ЯЁ][a-zа-яё]*)*$");
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(regExp);

    mainlayot1 = new QVBoxLayout(this);
    gorintlayot1 =new QHBoxLayout(this);
    QString forlabel1 = "Здравствуй, дорогой пользователь!";
    QString forlabel2 = "Введите свою фамилию (lastname): ";
    QString forlabel3 = "Введите свое имя (firstname): ";
    QString forline11 = "Фамилия (lastname)";
    QString forline12 = "Имя (firstname)";

    label11 = new QLabel(forlabel1,this);
    label11->setAlignment(Qt::AlignCenter);
    label12 = new QLabel(forlabel2,this);
    label13 = new QLabel(forlabel3,this);
    line11 = new QLineEdit();
    line11->setValidator(validator);
    line11->setPlaceholderText(forline11);
    line12 = new QLineEdit();
    line12->setValidator(validator);
    line12->setPlaceholderText(forline12);
    okey1 = new QPushButton("Ok",this);
    cancel1 = new QPushButton("Cancel",this);
    gorintlayot1->addWidget(okey1);
    gorintlayot1->addWidget(cancel1);

    mainlayot1->addWidget(label11);
    mainlayot1->addWidget(label12);
    mainlayot1->addWidget(line11);
    mainlayot1->addWidget(label13);
    mainlayot1->addWidget(line12);
    mainlayot1->addLayout(gorintlayot1);

    connect(cancel1, &QPushButton::clicked, this, &QDialog::reject);
    connect(okey1, &QPushButton::clicked,this, &Dialog_1::on_accept);
}


void Dialog_1::on_accept(){
    if (line11->text().isEmpty() || line12->text().isEmpty()){
        QMessageBox::warning(this, "Ошибка", "Фамилия (lastname) и Имя (firstname) не могут быть пустыми!");
    }
    else {
        lastname = line11->text();
        firstname = line12->text();
        QMessageBox::information(this, "Успешно!", "Приятного использования, " + lastname + " " + firstname + "!");
        emit userinformation(lastname, firstname);
        accept();
    }
}

Dialog_1::~Dialog_1(){
    delete label11;
    delete label12;
    delete label13;
    delete line11;
    delete line12;
    delete okey1;
    delete cancel1;
    delete gorintlayot1;
    delete mainlayot1;
}
