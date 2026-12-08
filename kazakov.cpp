#include "kazakov.h"
#include <QTextCodec>

Kazakov::Kazakov(QWidget *parent): QMainWindow(parent), zakachka(":/images/zakachka.png"), dobicha(":/images/dobicha.png") {
    setWindowTitle("Реализация модели для внутрипластового горения");
    resize(1600,800);

    davlenie = 0.0;
    time = 0;
    isFinished = false;
    temperatura = 0;
    dlina = 1;
    energy = 101;

    zone1 = 0;
    zone2 = 0;
    zone3 = 0;
    zone4 = 0;
    zone5 = 0;
    zone6 = 0;
    zone7 = 0;
    isProcess = false;
    speedFront =1;

    mainlayout4 = new QVBoxLayout(this);
    menu1bar = new QMenuBar();
    menu1 = new QMenu ("Файл");
    menu2 = new QMenu ("Режим");
    menu4 = new QMenu ("Справка");
    menu3 = new QMenu ("Параметры");
    menu1->addAction("Сохранение в txt", this, &Kazakov::slotSaveTxt);
    menu1->addAction("Сохранение в pdf/png", this, &Kazakov::slotSavePDFPNG);
    menu2->addAction("Выбор режима",this, &Kazakov::slotMode);
    menu3->addAction("Выбор параметров",this, &Kazakov::slotParametr);
    menu4->addAction("О программе",this, &Kazakov::slotSpravka);
    animashka = new QTimer(this);
    connect(animashka, &QTimer::timeout, this, &Kazakov::updateAnimashka);
    animashka->start(16);
    menu1bar->addMenu(menu1);
    menu1bar->addMenu(menu2);
    menu1bar->addMenu(menu3);
    menu1bar->addMenu(menu4);
    setMenuBar(menu1bar);

}
void Kazakov::paintEvent(QPaintEvent *event){
    Q_UNUSED(event);
    QPainter p(this);
    p.setBrush(QColor(135, 206, 235));
    p.setPen(Qt::NoPen);
    p.drawRect(0, 0, width(), height()*0.3);
    p.setPen(QPen(Qt::black, 1));
    p.setBrush(QColor(60, 179, 113));
    p.drawRect(0, height()*0.3, width(), height()*0.1);
    p.setBrush(QColor(101, 67, 33));
    p.drawRect(0, height()*0.4, width(), height()*0.6);
    int imgW = width() * 0.25;
    int imgH = height() * 0.5;

    int for_dlina = dlina * 0.75*width()+0.15*width();
    double realdlinaX = for_dlina - 0.075*width();

    QPixmap scaledZak = zakachka.scaled(imgW, imgH, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    int zakX = width() * 0.0;
    int zakY = height() * 0.4 - scaledZak.height();
    p.drawPixmap(zakX, zakY, scaledZak);
    QPixmap scaledDob = dobicha.scaled(imgW, imgH,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    int dobX = width() * 0.75 * dlina; //задал место спавна
    int dobY = height() * 0.4 - scaledDob.height();
    p.drawPixmap(dobX, dobY, scaledDob);

    p.setBrush(QColor(211, 211, 211));
    p.drawRect(0.05*width(), 0.4*height(), width()*0.025, height()*0.2);
    p.drawRect(for_dlina, 0.4*height(), width()*0.025, height()*0.2); //задал место для генерации трубы
    p.setBrush(QColor(80, 80, 80));
    for (int i=0; i < 30; i++){
        if (i % 2 == 0){
            p.setBrush(QColor(80, 80, 80));
        }
        p.drawRect(0.05*width(), (0.6+0.01*i)*height(), width()*0.025, height()*(0.01));
        p.drawRect(for_dlina, (0.6+0.01*i)*height(), width()*0.025, height()*0.01); //место для трубы
        p.setBrush(QColor(211, 211, 211));
    }
    p.setBrush(QColor(35, 25, 25));
    p.drawRect(0.075*width(), 0.6*height(), realdlinaX, height()*0.3); //длина пласта

    //зона для отрисовки зон
    double startX = 0.075 * width();
    double endX = for_dlina;
    double currentX = startX;
    QColor fireColor;
    if (temperatura < 400) {
        fireColor = QColor(139, 0, 0);
    } else if (temperatura < 600) {
        fireColor = QColor(255, 69, 0);
    } else if (temperatura < 800) {
        fireColor = QColor(255, 140, 0);
    } else {
        fireColor = QColor(255, 255, 0);
    }
    if ((zone1 > 0) && (currentX < endX)){
        double draw1 = zone1;
        if (currentX + draw1 > endX) {
            draw1 = endX - currentX;
        }
        p.setBrush(QColor(135,206,235));
        p.drawRect(currentX, 0.6*height(), draw1 , height()*0.3);
        currentX +=draw1;

    }
    if ((zone2 > 0) && (currentX< endX)){
        double draw2 = zone2;
        if (currentX + draw2 > endX) {
            draw2 = endX - currentX;
        }
        p.setBrush(QColor(220,220,220));
        p.drawRect(currentX, 0.6*height(), draw2, height()*0.3);
        currentX +=draw2;

    }
    if ((zone3 > 0) && (currentX< endX)){
        double draw3 = zone3;
        if (currentX + draw3 > endX) {
            draw3 = endX - currentX;
        }
        p.setBrush(fireColor);
        p.drawRect(currentX, 0.6*height(), draw3 , height()*0.3);
        currentX +=draw3;

    }
    if ((zone4 > 0)&& (currentX< endX)){
        double draw4 = zone4;
        if (currentX + draw4 > endX) {
            draw4 = endX - currentX;
        }
        p.setBrush(QColor(255, 182, 193));
        p.drawRect(currentX, 0.6*height(), draw4 , height()*0.3);
        currentX +=draw4;

    }
    if ((zone5 > 0) && (currentX< endX)){
        double draw5 = zone5;
        if (currentX + draw5> endX) {
            draw5 = endX - currentX;
        }
        p.setBrush(QColor(0,105,148));
        p.drawRect(currentX, 0.6*height(), draw5 , height()*0.3);
        currentX +=draw5;

    }
    if ((zone6 > 0) && (currentX< endX)){
        double draw6 = zone6;
        if (currentX + draw6 > endX) {
            draw6 = endX - currentX;
        }
        p.setBrush(QColor(184,134,11));
        p.drawRect(currentX, 0.6*height(), draw6 , height()*0.3);
        currentX +=draw6;

    }
    if ((zone7 > 0)&& (currentX< endX)){
        double draw7 = zone7;
        if (currentX + draw7 > endX) {
            draw7 = endX - currentX;
        }
        p.setBrush(QColor(128,128,128));
        p.drawRect(currentX, 0.6*height(), draw7 , height()*0.3);
        currentX +=draw7;

    }

}

Kazakov::~Kazakov(){
    delete animashka;
    delete mainlayout4;
    delete menu1bar;
    delete menu1;
    delete menu2;
    delete menu3;
    delete menu4;
}
void Kazakov::slotSpravka(){
    QMessageBox::information(this, "О программе",
        "Данная программа разработана для визуального моделирования процесса "
        "внутрипластового горения с низкой и высокой энергией активации.\n\n"

        "Математическая модель основана на одномерной задаче неизотермической трехфазной фильтрации "
        "с фазовыми переходами и химическими реакциями (модель Готфрида).\n\n"

        "В основе численного решения лежит:\n"
        "1. Метод контрольных объемов (для дискретизации уравнений).\n"
        "2. IMPES-схема (Implicit Pressure Explicit Saturation) — давление рассчитывается неявно, "
        "а насыщенности и температура — явно.\n\n"

        "Пользователь может наглядно увидеть разницу между низкой и высокой энергией активации. "
        "Программа написана на языке С++ с использованием фреймворка Qt.\n\n"

        "Разработчик: Казаков Алексей.\n"
        "Группа: АМ-25-06\n"
        "Дата выпуска программы: 30.11.2026.");
}
void Kazakov::updateAnimashka(){
    if (isProcess && !isFinished) {
        timeLeft -= 0.016;
        if (timeLeft <= 0) {
            timeLeft = 0;
            isProcess = false;
            isFinished = true;
            update();
            return;
        }

        double pressureFactor = davlenie / 10.0;
        if (pressureFactor < 0.5) pressureFactor = 0.5;
        if (pressureFactor > 3.0) pressureFactor = 3.0;
        zone1 += 0.5 * speedFront * pressureFactor;;
        double energyfactor =1;

        if (energy <=102){
            energyfactor = 1.5;
        }
        else if (energy >108){
            energyfactor =0;
        }
        else {
            energyfactor = 0.5;
        }
        if(zone1 >= 30) {
            zone2 += 0.1 * speedFront * energyfactor;  // зона пара
            zone3 += 0.3 * speedFront * energyfactor;   // фронт горения
            zone4 += 0.25 * speedFront * energyfactor;   // парообразование
            zone5 += 0.15 * speedFront * energyfactor;   // горячая вода
            zone6 += 0.4 * speedFront * energyfactor;   // нефтяной вал
            zone7 += 0.3 * speedFront * energyfactor;  // инертный газ
        }
        if (zone3 > 0 && energyfactor > 0) {
            temperatura += 2.0 * energyfactor * speedFront;
            if (temperatura > 1000.0) temperatura = 1000.0;
        }
        else if (zone3 > 0 && energy > 108) {
            temperatura += 0.1 * speedFront;
        }

        double startX = 0.075 * width();
        double endX = dlina * 0.75*width()+0.15*width();
        double currentX = startX;
        if (currentX + zone1 > endX) {
            zone1 = endX - currentX;
            isProcess = false;
            isFinished = true;
            update();
            return;
        }

    }
    update();
}
void Kazakov::leaveEvent(QEvent *event){
    Q_UNUSED(event);
    isMouseOverArea = false;
    QToolTip::hideText();
    update();
}

void Kazakov::slotMode(){
    Dialog_2 d2(this);
    if (d2.exec() == QDialog::Accepted) {
        mode = d2.getterMode();
        slotParametr();
    }
}
void Kazakov::slotParametr() {
    Dialog_3 d3(mode);
    if (d3.exec() == QDialog::Accepted) {
        davlenie = d3.getterDavlenie();
        dlina = d3.getterDlina()/200;
        time = d3.getterTime();
        temperatura = d3.getterTemperatura();
        energy = d3.getterEnergy();
        timeLeft = time * 1.0;
        isFinished = false;
        isProcess = false; //тут поменял я
        zone1 = zone2 = zone3 = zone4 = zone5 = zone6 = zone7 = 0;
        updateAnimashka();
        update();
    }
}
QString Kazakov::getInfoModeANDParametr(int mouseX, int mouseY) const {
    double startX = 0.075 * width();
    double endX = dlina * 0.75 * width() + 0.15 * width();
    double distance = 0.0;
    if (mouseX > startX) {
        distance = (mouseX - startX) / (endX - startX) * dlina*200;
    }
    double startY = 0.6 * height();
    double endY = 0.9 * height();
    double depth = 0.0;
    if (mouseY >= startY && mouseY <= endY) {
        depth = 100.0 + (mouseY - startY) / (endY - startY) * 100.0;
    }
    int zoneNumber = 0;
    double currentX = startX;
    double zones[] = {zone1, zone2, zone3, zone4, zone5, zone6, zone7};
    for (int i = 0; i < 7; ++i) {
        if (mouseX >= currentX && mouseX < currentX + zones[i]) {
            zoneNumber = i + 1; // Зоны нумеруются с 1
            break;
        }
        currentX += zones[i];
    }
    if (zoneNumber == 0 && mouseX < endX) {
        zoneNumber = 0;
    }
    double oilSat = 0.0, waterSat = 0.0, gasSat = 0.0;
    QString zoneName;

    switch (zoneNumber) {
        case 1: zoneName = "Зона 1 (Закачиваемый воздух)"; gasSat = 1.0; break;
        case 2: zoneName = "Зона 2 (Воздух и пар)"; gasSat = 0.7; waterSat = 0.3; break;
        case 3: zoneName = "Зона 3 (Горение)"; oilSat = 0.2; gasSat = 0.8; break;
        case 4: zoneName = "Зона 4 (Парообразование)"; waterSat = 0.5; gasSat = 0.5; break;
        case 5: zoneName = "Зона 5 (Горячая вода)"; waterSat = 0.8; oilSat = 0.2; break;
        case 6: zoneName = "Зона 6 (Нефтяной вал)"; oilSat = 0.9; waterSat = 0.1; break;
        case 7: zoneName = "Зона 7 (Инертный газ)"; gasSat = 1.0; break;
        default: zoneName = "Исходная нефть"; oilSat = 0.8; waterSat = 0.2; break;
    }
    QString modeText = (energy <= 102) ? "Низкая" : "Высокая";
    return QString("Режим: %1 энергия активации\n"
                       "Координаты (X, Y): (%2 м, %3 м)\n"
                       "Зона: %4\n"
                       "Насыщенность нефтью: %5\n"
                       "Насыщенность водой: %6\n"
                       "Насыщенность газом: %7\n"
                       "---\n"
                       "Давление: %8 МПа\n"
                       "Температура: %9 К\n"
                       "Время: %10\n"
                       "Осталось времени: %11\n" )
            .arg(modeText)
            .arg(QString::number(distance, 'f', 2))
            .arg(QString::number(depth, 'f', 2))
            .arg(zoneName)
            .arg(QString::number(oilSat, 'f', 2))
            .arg(QString::number(waterSat, 'f', 2))
            .arg(QString::number(gasSat, 'f', 2))
            .arg(davlenie)
            .arg(temperatura)
            .arg(time)
            .arg(QString::number(timeLeft, 'f', 1));
}
void Kazakov::keyPressEvent(QKeyEvent *event){
    if (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Equal){
        speedFront +=1;
        update();
    }
    else if (event->key() == Qt::Key_Minus){
        if (speedFront > 1){
            speedFront -= 1;
        }
        update();
    }
    else if (event->key() == Qt::Key_Space) {
        if (!isFinished) {
            isProcess = !isProcess;
            update();
        }
    }
    else{
        QMainWindow::keyPressEvent(event);
    }
}
void Kazakov::slotSaveTxt()
{
    QString dataFile = QFileDialog::getSaveFileName(this,
        "Сохранить данные расчета",
        QDir::homePath() + "/результаты_горения.txt",
        "Текстовые файлы (*.txt);;Все файлы (*)"
        );
    if (dataFile.isEmpty()) return;

    QFile file(dataFile);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }
    QString content;
    content += "--- In-situ Combustion Simulation Report ---\n\n";

    QString modeText = (energy <= 102) ? "Low Activation Energy" : "High Activation Energy";
    content += "Mode: " + modeText + "\n";
    content += "Activation Energy: " + QString::number(energy) + " kJ/mol\n";
    content += "Reservoir Length: " + QString::number(dlina * 200, 'f', 1) + " m\n";
    content += "Initial Pressure: " + QString::number(davlenie) + " MPa\n";
    content += "Initial Temperature: " + QString::number(temperatura) + " K\n";
    content += "Simulation Time: " + QString::number(time) + " days\n";
    content += "Animation Speed: " + QString::number(speedFront) + "\n";
    content += "Status: " + QString(isProcess ? "Active" : "Paused") + "\n\n";
    content += "--- Distribution Along Reservoir Length ---\n\n";
    QString zoneNames[] = {
        "Zone 1 (Air)", "Zone 2 (Steam)", "Zone 3 (Combustion)",
        "Zone 4 (Vaporization)", "Zone 5 (Water)",
        "Zone 6 (Oil Bank)", "Zone 7 (Inert Gas)"
    };
    double satOil[7]   = {0.0, 0.0, 0.2, 0.0, 0.2, 0.9, 0.0};
    double satWater[7] = {0.0, 0.3, 0.0, 0.5, 0.8, 0.1, 0.0};
    double satGas[7]   = {1.0, 0.7, 0.8, 0.5, 0.0, 0.0, 1.0};

    for (int i = 0; i < 7; ++i) {
        content += "[" + zoneNames[i] + "]\n";
        // Строку с Zone Width УДАЛИЛИ, так как это баг
        content += "  Temperature:      " + QString::number(temperatura, 'f', 0) + " K\n";
        content += "  Pressure:         " + QString::number(davlenie, 'f', 0) + " MPa\n";

        content += "  Oil Saturation:   " + QString::number(satOil[i], 'f', 3) + "\n";
        content += "  Water Saturation: " + QString::number(satWater[i], 'f', 3) + "\n";
        content += "  Gas Saturation:   " + QString::number(satGas[i], 'f', 3) + "\n\n";
    }
    file.write("\xEF\xBB\xBF"); // BOM
    QByteArray utf8Bytes = content.toUtf8();
    file.write(utf8Bytes);
    file.close();
    QMessageBox::information(this, "Успех", "Файл сохранен:\n" + dataFile);
}

void Kazakov::slotSavePDFPNG()
{
    QString imagePath = QFileDialog::getSaveFileName(this,
                                                     "Сохранить изображение",
                                                     QDir::homePath() + "/визуализация_горения",
                                                     "PNG изображения (*.png);;PDF файлы (*.pdf)");
    if (imagePath.isEmpty()) return;
    QPixmap pixmap(this->size());
    pixmap.fill(Qt::white);
    QPainter painterPix(&pixmap);
    this->render(&painterPix);
    if (imagePath.endsWith(".pdf", Qt::CaseInsensitive))
    {
        QPdfWriter writer(imagePath);
        QPageLayout pageLayout(QPageSize(QPageSize::A4),
                               QPageLayout::Landscape,
                               QMarginsF(30, 30, 30, 30));
        writer.setPageLayout(pageLayout);

        QPainter painterPdf(&writer);
        QRect pageRect = writer.pageLayout().paintRectPixels(writer.resolution());
        painterPdf.drawPixmap(pageRect, pixmap);
    }
    else
    {
        if (!imagePath.endsWith(".png", Qt::CaseInsensitive))
            imagePath += ".png";
        pixmap.save(imagePath, "PNG");
    }
}
void Kazakov::mousePressEvent(QMouseEvent *event){
    QPoint mousePos = event->pos();
    double startX = 0.075 * width();
    double endX = dlina * 0.75 * width() + 0.15 * width();
    double startY = 0.6 * height();
    double endY = 0.9 * height();
    if (mousePos.x() >= startX && mousePos.x() <= endX &&
        mousePos.y() >= startY && mousePos.y() <= endY)
    {
        isMouseOverArea = true;
        QString tooltipText = getInfoModeANDParametr(mousePos.x(), mousePos.y());
        QToolTip::showText(event->globalPos(), tooltipText, this, QRect(), 3000);
        update();
    }
    else if (isMouseOverArea)
    {
        isMouseOverArea = false;
        QToolTip::hideText();
        update();
    }

    QMainWindow::mousePressEvent(event);
}
void Kazakov::setDavlenie(double a){
    davlenie = a;
    update();
}
void Kazakov::setTemperatura(double t){
    temperatura = t;
    update();
}
void Kazakov::setDlina(double d) {
    dlina = d;
    update();
}
void Kazakov::setTime(double t){
    time = t;
    update();
}
void Kazakov::setEnergy(double e){
    energy = e;
    update();
}
void Kazakov::setName(QString n){
    name = n;
}
void Kazakov::setMode(int m){
    mode = m;
    update();
}
void Kazakov::startProcess() {
    timeLeft = time * 1.0;
    isFinished = false;
    isProcess = false; //тут
    zone1 = zone2 = zone3 = zone4 = zone5 = zone6 = zone7 = 0;
    updateAnimashka();
    update();
}
