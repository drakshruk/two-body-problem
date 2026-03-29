#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Создаем QCustomPlot для verlet
    m_verletPlot = new QCustomPlot(this);
    QWidget *verlet_placeholder = ui->verlet_placeholder_widget;
    QLayout *verlet_layout = verlet_placeholder->layout();
    if (!verlet_layout) {
        verlet_layout = new QVBoxLayout(verlet_placeholder);
        verlet_placeholder->setLayout(verlet_layout);
    }
    QLayoutItem *verlet_child;
    while ((verlet_child = verlet_layout->takeAt(0)) != nullptr) {
        delete verlet_child->widget();
        delete verlet_child;
    }
    verlet_layout->addWidget(m_verletPlot);


    // Создаем QCustomPlot для verlet_dev
    m_verlet_devPlot = new QCustomPlot(this);
    QWidget *verlet_dev_placeholder = ui->verlet_dev_placeholder_widget;
    QLayout *verlet_dev_layout = verlet_dev_placeholder->layout();
    if (!verlet_dev_layout) {
        verlet_dev_layout = new QVBoxLayout(verlet_dev_placeholder);
        verlet_dev_placeholder->setLayout(verlet_dev_layout);
    }
    QLayoutItem *verlet_dev_child;
    while ((verlet_dev_child = verlet_dev_layout->takeAt(0)) != nullptr) {
        delete verlet_dev_child->widget();
        delete verlet_dev_child;
    }
    verlet_dev_layout->addWidget(m_verlet_devPlot);


    //==============================================================
    // Создаем QCustomPlot для verlet
    m_pos1Plot = new QCustomPlot(this);
    QWidget *pos1_placeholder = ui->widget;
    QLayout *pos1_layout = pos1_placeholder->layout();
    if (!pos1_layout) {
        pos1_layout = new QVBoxLayout(pos1_placeholder);
        pos1_placeholder->setLayout(pos1_layout);
    }
    QLayoutItem *pos1_child;
    while ((pos1_child = pos1_layout->takeAt(0)) != nullptr) {
        delete pos1_child->widget();
        delete pos1_child;
    }
    pos1_layout->addWidget(m_pos1Plot);


    // Создаем QCustomPlot для verlet_dev
    m_pos2Plot = new QCustomPlot(this);
    QWidget *pos2_placeholder = ui->widget_2;
    QLayout *pos2_layout = pos2_placeholder->layout();
    if (!pos2_layout) {
        pos2_layout = new QVBoxLayout(pos2_placeholder);
        pos2_placeholder->setLayout(pos2_layout);
    }
    QLayoutItem *pos2_child;
    while ((pos2_child = pos2_layout->takeAt(0)) != nullptr) {
        delete pos2_child->widget();
        delete pos2_child;
    }
    pos2_layout->addWidget(m_pos2Plot);


    //==============================================================

    // Создаем QCustomPlot для rkn4
    m_rkn4Plot = new QCustomPlot(this);
    QWidget *rkn4_placeholder = ui->rkn4_placeholder_widget;
    QLayout *rkn4_layout = rkn4_placeholder->layout();
    if (!rkn4_layout) {
        rkn4_layout = new QVBoxLayout(rkn4_placeholder);
        rkn4_placeholder->setLayout(rkn4_layout);
    }
    QLayoutItem *rkn4_child;
    while ((rkn4_child = rkn4_layout->takeAt(0)) != nullptr) {
        delete rkn4_child->widget();
        delete rkn4_child;
    }
    rkn4_layout->addWidget(m_rkn4Plot);

    // Создаем QCustomPlot для rkn4_dev
    m_rkn4_devPlot = new QCustomPlot(this);
    QWidget *rkn4_dev_placeholder = ui->rkn4_dev_placeholder_widget;
    QLayout *rkn4_dev_layout = rkn4_dev_placeholder->layout();
    if (!rkn4_dev_layout) {
        rkn4_dev_layout = new QVBoxLayout(rkn4_dev_placeholder);
        rkn4_dev_placeholder->setLayout(rkn4_dev_layout);
    }
    QLayoutItem *rkn4_dev_child;
    while ((rkn4_dev_child = rkn4_dev_layout->takeAt(0)) != nullptr) {
        delete rkn4_dev_child->widget();
        delete rkn4_dev_child;
    }
    rkn4_dev_layout->addWidget(m_rkn4_devPlot);

    // Устанавливаем начальные значения в поля ввода
    ui->time_edit->setText("10.0");
    ui->steps_edit->setText("1000");
    ui->distance_edit->setText("1.0");
    ui->grav_edit->setText("1.0");
    ui->spinBox->setValue(300);

//    ui->initial_comboBox->addItem("Круговая орбита");
//    ui->initial_comboBox->addItem("Случайная орбита");
//    ui->initial_comboBox->addItem("Нулевая орбита");
    // Настраивваем график
    setupCustomPlot();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupCustomPlot()
{
    // ========== График полной энергии для Верле ==========
    m_verletPlot->setBackground(Qt::white);
    m_verletPlot->xAxis->setLabel("Время");
    m_verletPlot->yAxis->setLabel("Полная энергия");
    m_verletPlot->addGraph();
    m_verletPlot->graph(0)->setPen(QPen(Qt::blue, 2));
    m_verletPlot->graph(0)->setName("Верле");
    m_verletPlot->legend->setVisible(true);
    m_verletPlot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_verletPlot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_verletPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);


    // ========== График полной энергии для Верле ==========
    m_pos1Plot->setBackground(Qt::white);
    m_pos1Plot->xAxis->setLabel("Время");
    m_pos1Plot->yAxis->setLabel("Расстояние");
    m_pos1Plot->addGraph();
    m_pos1Plot->addGraph();
    m_pos1Plot->graph(0)->setPen(QPen(Qt::blue, 2));
    m_pos1Plot->graph(0)->setName("Верле - 1 точка");
    m_pos1Plot->graph(1)->setPen(QPen(Qt::red, 2));
    m_pos1Plot->graph(1)->setName("Верле - 2 точка");
    m_pos1Plot->legend->setVisible(true);
    m_pos1Plot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_pos1Plot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_pos1Plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    // ========== График отклонения энергии для Верле ==========
    m_verlet_devPlot->setBackground(Qt::white);
    m_verlet_devPlot->xAxis->setLabel("Время");
    m_verlet_devPlot->yAxis->setLabel("ΔE = E(t) - E(0)");
    m_verlet_devPlot->addGraph();
    m_verlet_devPlot->graph(0)->setPen(QPen(Qt::blue, 2));
    m_verlet_devPlot->graph(0)->setName("Отклонение (Верле)");
    m_verlet_devPlot->legend->setVisible(true);
    m_verlet_devPlot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_verlet_devPlot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_verlet_devPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    m_pos2Plot->setBackground(Qt::white);
    m_pos2Plot->xAxis->setLabel("Время");
    m_pos2Plot->yAxis->setLabel("Расстояние");
    m_pos2Plot->addGraph();
    m_pos2Plot->addGraph();
    m_pos2Plot->graph(0)->setPen(QPen(Qt::blue, 2));
    m_pos2Plot->graph(0)->setName("РКН4 - 1 точка");
    m_pos2Plot->graph(1)->setPen(QPen(Qt::red, 2));
    m_pos2Plot->graph(1)->setName("РКН4 - 2 точка");
    m_pos2Plot->legend->setVisible(true);
    m_pos2Plot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_pos2Plot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_pos2Plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    // ========== График полной энергии для РКН4 ==========
    m_rkn4Plot->setBackground(Qt::white);
    m_rkn4Plot->xAxis->setLabel("Время");
    m_rkn4Plot->yAxis->setLabel("Полная энергия");
    m_rkn4Plot->addGraph();
    m_rkn4Plot->graph(0)->setPen(QPen(Qt::red, 2));
    m_rkn4Plot->graph(0)->setName("РКН4");
    m_rkn4Plot->legend->setVisible(true);
    m_rkn4Plot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_rkn4Plot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_rkn4Plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    // ========== График отклонения энергии для РКН4 ==========
    m_rkn4_devPlot->setBackground(Qt::white);
    m_rkn4_devPlot->xAxis->setLabel("Время");
    m_rkn4_devPlot->yAxis->setLabel("ΔE = E(t) - E(0)");
    m_rkn4_devPlot->addGraph();
    m_rkn4_devPlot->graph(0)->setPen(QPen(Qt::red, 2));
    m_rkn4_devPlot->graph(0)->setName("Отклонение (РКН4)");
    m_rkn4_devPlot->legend->setVisible(true);
    m_rkn4_devPlot->legend->setBrush(QBrush(QColor(255,255,255,200)));
    m_rkn4_devPlot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop|Qt::AlignRight);
    m_rkn4_devPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
}

void MainWindow::updatePlot()
{
    if (!verletres && !rkn4res) {
        qDebug() << "Нет данных для отображения";
        return;
    }

    // ========== Обновляем график полной энергии для Верле ==========
    if (verletres) {
        m_verletPlot->graph(0)->data()->clear();
        QVector<double> verlet_time = QVector<double>::fromStdVector(verletres->time);
        QVector<double> verlet_energy = QVector<double>::fromStdVector(verletres->energy);
        m_verletPlot->graph(0)->setData(verlet_time, verlet_energy);

        // Автомасштабирование
        m_verletPlot->rescaleAxes();
        m_verletPlot->xAxis->scaleRange(1.05);
        m_verletPlot->yAxis->scaleRange(1.05);
        m_verletPlot->replot();

        qDebug() << "График полной энергии Верле обновлен. Шагов:" << verletres->time.size();
    }

    if (verletres) {
        m_pos1Plot->graph(0)->data()->clear();
        m_pos1Plot->graph(1)->data()->clear();
        QVector<double> verlet_time = QVector<double>::fromStdVector(verletres->time);
        QVector<Vector3> verlet_pos1 = QVector<Vector3>::fromStdVector(verletres->pos1);
        QVector<Vector3> verlet_pos2 = QVector<Vector3>::fromStdVector(verletres->pos2);
        QVector<double> verlet_dist1, verlet_dist2;
        for(int i = 0; i < verlet_pos1.size(); i++) {
            verlet_dist1.push_back(verlet_pos1[i].length());
            verlet_dist2.push_back(verlet_pos2[i].length());
        }
        m_pos1Plot->graph(0)->setData(verlet_time, verlet_dist1);
        m_pos1Plot->graph(1)->setData(verlet_time, verlet_dist2);

        // Автомасштабирование
        m_pos1Plot->rescaleAxes();
        m_pos1Plot->xAxis->scaleRange(1.05);
        m_pos1Plot->yAxis->scaleRange(1.05);
        m_pos1Plot->replot();

        qDebug() << "График расстояния Верле обновлен. Шагов:" << verletres->time.size();
    }

    // ========== Обновляем график отклонения для Верле ==========
    if (verletres) {
        m_verlet_devPlot->graph(0)->data()->clear();
        QVector<double> verlet_time = QVector<double>::fromStdVector(verletres->time);
        QVector<double> verlet_dev_energy(verletres->energy.size());
        double E0_verlet = verletres->energy[0];

        for (size_t i = 0; i < verletres->energy.size(); ++i) {
            verlet_dev_energy[i] = verletres->energy[i] - E0_verlet;
        }

        m_verlet_devPlot->graph(0)->setData(verlet_time, verlet_dev_energy);

        // Автомасштабирование
        m_verlet_devPlot->rescaleAxes();
        m_verlet_devPlot->xAxis->scaleRange(1.05);
        double maxDev = std::abs(*std::max_element(verlet_dev_energy.begin(), verlet_dev_energy.end(),
            [](double a, double b) { return std::abs(a) < std::abs(b); }));
        if (maxDev > 0) {
            m_verlet_devPlot->yAxis->scaleRange(1.5);
        }
        m_verlet_devPlot->replot();

        qDebug() << "График отклонения Верле обновлен.";
    }

    // ========== Обновляем график расстояния для РКН4 ==========
    if (rkn4res) {
        m_pos2Plot->graph(0)->data()->clear();
        m_pos2Plot->graph(1)->data()->clear();
        QVector<double> rkn4_time = QVector<double>::fromStdVector(rkn4res->time);
        QVector<Vector3> rkn4_pos1 = QVector<Vector3>::fromStdVector(rkn4res->pos1);
        QVector<Vector3> rkn4_pos2 = QVector<Vector3>::fromStdVector(rkn4res->pos2);
        QVector<double> rkn4_dist1, rkn4_dist2;
        for(int i = 0; i < rkn4_pos1.size(); i++) {
            rkn4_dist1.push_back(rkn4_pos1[i].length());
            rkn4_dist2.push_back(rkn4_pos2[i].length());
        }
        m_pos2Plot->graph(0)->setData(rkn4_time, rkn4_dist1);
        m_pos2Plot->graph(1)->setData(rkn4_time, rkn4_dist2);

        // Автомасштабирование
        m_pos2Plot->rescaleAxes();
        m_pos2Plot->xAxis->scaleRange(1.05);
        m_pos2Plot->yAxis->scaleRange(1.05);
        m_pos2Plot->replot();

        qDebug() << "График расстояния РКН4 обновлен. Шагов:" << rkn4res->time.size();
    }

    // ========== Обновляем график полной энергии для РКН4 ==========
    if (rkn4res) {
        m_rkn4Plot->graph(0)->data()->clear();
        QVector<double> rkn4_time = QVector<double>::fromStdVector(rkn4res->time);
        QVector<double> rkn4_energy = QVector<double>::fromStdVector(rkn4res->energy);
        m_rkn4Plot->graph(0)->setData(rkn4_time, rkn4_energy);

        // Автомасштабирование
        m_rkn4Plot->rescaleAxes();
        m_rkn4Plot->xAxis->scaleRange(1.05);
        m_rkn4Plot->yAxis->scaleRange(1.05);
        m_rkn4Plot->replot();

        qDebug() << "График полной энергии РКН4 обновлен. Шагов:" << rkn4res->time.size();
    }
    // ========== Обновляем график отклонения для РКН4 ==========
    if (rkn4res) {
        m_rkn4_devPlot->graph(0)->data()->clear();
        QVector<double> rkn4_time = QVector<double>::fromStdVector(rkn4res->time);
        QVector<double> rkn4_dev_energy(rkn4res->energy.size());
        double E0_rkn4 = rkn4res->energy[0];

        for (size_t i = 0; i < rkn4res->energy.size(); ++i) {
            rkn4_dev_energy[i] = rkn4res->energy[i] - E0_rkn4;
        }

        m_rkn4_devPlot->graph(0)->setData(rkn4_time, rkn4_dev_energy);

        // Автомасштабирование
        m_rkn4_devPlot->rescaleAxes();
        m_rkn4_devPlot->xAxis->scaleRange(1.05);
        double maxDev = std::abs(*std::max_element(rkn4_dev_energy.begin(), rkn4_dev_energy.end(),
            [](double a, double b) { return std::abs(a) < std::abs(b); }));
        if (maxDev > 0) {
            m_rkn4_devPlot->yAxis->scaleRange(1.5);
        }
        m_rkn4_devPlot->replot();

        qDebug() << "График отклонения РКН4 обновлен.";
    }
}

void MainWindow::on_time_edit_editingFinished()
{
    bool ok;
    m_time = ui->time_edit->text().toDouble(&ok);
    if (ok && m_time > 0) {
        // Пересчитываем dt при изменении времени
        m_dt = m_time / m_numSteps;
        qDebug() << "Время изменено:" << m_time << "dt:" << m_dt;
    } else {
        qDebug() << "Ошибка: некорректное время";
        ui->time_edit->setText(QString::number(m_time));
    }
}


void MainWindow::on_grav_edit_editingFinished()
{
    bool ok;
    m_grav = ui->grav_edit->text().toDouble(&ok);
    if (!ok || m_grav <= 0) {
        qDebug() << "Ошибка: некорректная гравитационная постоянная";
        ui->grav_edit->setText(QString::number(m_grav));
    } else {
        qDebug() << "Гравитационная постоянная:" << m_grav;
    }
}


void MainWindow::on_distance_edit_editingFinished()
{
    bool ok;
    m_distance = ui->distance_edit->text().toDouble(&ok);
    if (!ok || m_distance <= 0) {
        qDebug() << "Ошибка: некорректное расстояние";
        ui->distance_edit->setText(QString::number(m_distance));
    } else {
        qDebug() << "Расстояние:" << m_distance;
    }
}


void MainWindow::on_steps_edit_editingFinished()
{
    bool ok;
    m_numSteps = ui->steps_edit->text().toInt(&ok);
    if (ok && m_numSteps > 0) {
        // Пересчитываем dt при изменении количества шагов
        m_dt = m_time / m_numSteps;
        qDebug() << "Количество шагов:" << m_numSteps << "dt:" << m_dt;
    } else {
        qDebug() << "Ошибка: некорректное количество шагов";
        ui->steps_edit->setText(QString::number(m_numSteps));
    }
}


void MainWindow::on_compute_button_clicked()
{
    qDebug() << "=== Начало расчета ===";
    qDebug() << "Параметры:";
    qDebug() << "  Время:" << m_time;
    qDebug() << "  Шаги:" << m_numSteps;
    qDebug() << "  dt:" << m_dt;
    qDebug() << "  Расстояние:" << m_distance;
    qDebug() << "  G:" << m_grav;

    // Удаляем старые результаты
    verletres = nullptr;
    rkn4res = nullptr;

    // Создаем и настраиваем решатели
    TwoBodySolver verletSolver(m_dt, m_grav);
    TwoBodySolver rkn4Solver(m_dt, m_grav);

    // Задаем начальные данные

    /*
     * omega = sqrt(G / (4.0 * r * r * r))
     * T = 2 * pi / omega
     *
     * delta_t для Верлета должна быть меньше pi / omega
     * Лучше брать в районе 0.01 периода T - 0.05 периода T
     * т.к. если сильно меньше то погрешность быстро накапливается
     *
     * delta_t для РКН4 должна быть меньше 2.78 / omega
     * Лучше брать в районе 0.01 периода T - 0.05 периода T
     * ещё и систему лучше брать приближенную к реальности,
     * т.к. если период маленький (т.е. G большая а расстояние нет)
     * то погрешность тоже быстро накапливается
     */

//    if(ui->initial_comboBox->currentText() == "Круговая орбита") {
        verletSolver.initCircularOrbit(m_distance);
        rkn4Solver.initCircularOrbit(m_distance);
//    }
//    else if(ui->initial_comboBox->currentText() == "Случайная орбита") {
//        int temp = ui->spinBox->value();
//        verletSolver.initRandomVelocities(temp, m_distance);
//        rkn4Solver.initRandomVelocities(temp, m_distance);
//    }
//    else if(ui->initial_comboBox->currentText() == "Нулевая орбита") {
//        verletSolver.initZeroVelocities(m_distance);
//        rkn4Solver.initZeroVelocities(m_distance);
//    }

    qDebug() << "Начальная энергия:" << verletSolver.computeTotalEnergy();

    // Запускаем расчеты
    qDebug() << "Запуск метода Верле...";
    verletres = new Result(verletSolver.solveVerlet(m_numSteps));
    qDebug() << "  Завершено. Конечная энергия:" << verletres->energy.back();

    qDebug() << "Запуск метода РКН4...";
    rkn4res = new Result(rkn4Solver.solveRKN4(m_numSteps));
    qDebug() << "  Завершено. Конечная энергия:" << rkn4res->energy.back();

    // Обновляем графики
    updatePlot();

    // Выводим статистику сохранения энергии
    double E0 = verletres->energy[0];
    double maxDevVerlet = 0, maxDevRKN4 = 0;
    for (size_t i = 0; i < verletres->energy.size(); ++i) {
        maxDevVerlet = std::max(maxDevVerlet, std::abs(verletres->energy[i] - E0));
    }
    for (size_t i = 0; i < rkn4res->energy.size(); ++i) {
        maxDevRKN4 = std::max(maxDevRKN4, std::abs(rkn4res->energy[i] - E0));
    }

    qDebug() << "=== Статистика сохранения энергии ===";
    qDebug() << "Начальная энергия:" << E0;
    qDebug() << "Макс. отклонение (Верле):" << maxDevVerlet
             << "(" << (maxDevVerlet / std::abs(E0) * 100) << "%)";
    qDebug() << "Макс. отклонение (РКН4):" << maxDevRKN4
             << "(" << (maxDevRKN4 / std::abs(E0) * 100) << "%)";


    qDebug() << "=== Расчет завершен ===";
//    qDebug() << " verlet positions for m1 ";
//    qDebug() << " ";
//    qDebug() << " ";
//    qDebug() << " ";

//    for(int i = 0; i < verletres->pos1.size(); i++) {
//        qDebug() << verletres->pos1[i].x << verletres->pos1[i].y << verletres->pos1[i].z;
//    }


//    qDebug() << " verlet positions for m2 ";
//    qDebug() << " ";
//    qDebug() << " ";
//    qDebug() << " ";

//    for(int i = 0; i < verletres->pos2.size(); i++) {
//        qDebug() << verletres->pos2[i].x << verletres->pos2[i].y << verletres->pos2[i].z;
//    }


//    qDebug() << " rkn4 positions for m1 ";
//    qDebug() << " ";
//    qDebug() << " ";
//    qDebug() << " ";

//    for(int i = 0; i < rkn4res->pos1.size(); i++) {
//        qDebug() << rkn4res->pos1[i].x << rkn4res->pos1[i].y << rkn4res->pos1[i].z;
//    }


//    qDebug() << " rkn4 positions for m2 ";
//    qDebug() << " ";
//    qDebug() << " ";
//    qDebug() << " ";

//    for(int i = 0; i < rkn4res->pos2.size(); i++) {
//        qDebug() << rkn4res->pos2[i].x << rkn4res->pos2[i].y << rkn4res->pos2[i].z;
//    }
}

