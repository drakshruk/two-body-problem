#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <cmath>
#include <vector>
#include <stdexcept>
#include "qcustomplot.h"
#include <random>

// ============================================================================
// Векторная математика (3D)
// ============================================================================
struct Vector3 {
    double x, y, z;

    Vector3(double x_ = 0, double y_ = 0, double z_ = 0) : x(x_), y(y_), z(z_) {}

    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(double scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    Vector3& operator+=(const Vector3& other) {
        x += other.x; y += other.y; z += other.z;
        return *this;
    }

    Vector3& operator*=(double scalar) {
        x *= scalar; y *= scalar; z *= scalar;
        return *this;
    }

    double length() const {
        return std::sqrt(x*x + y*y + z*z);
    }

    double lengthSq() const {
        return x*x + y*y + z*z;
    }
};

// ============================================================================
// Структура частицы
// ============================================================================
struct Particle {
    Vector3 position;
    Vector3 velocity;
    double mass;

    Particle(double m = 1.0) : mass(m) {}
};

// ============================================================================
// Результаты моделирования
// ============================================================================
struct Result {
    std::vector<double> time;        // моменты времени
    std::vector<double> energy;      // полная энергия
    std::vector<Vector3> pos1;       // позиции частицы 1
    std::vector<Vector3> pos2;       // позиции частицы 2
    std::vector<Vector3> vel1;       // скорости частицы 1
    std::vector<Vector3> vel2;       // скорости частицы 2
};

// ============================================================================
// Основной класс решателя
// ============================================================================
class TwoBodySolver {
public:
    TwoBodySolver(double dt = 0.01, double G = 6.7e-11)
        : m_dt(dt), m_G(G), m_p1(1.0), m_p2(1.0) {}

    // Инициализация круговой орбиты
    void initCircularOrbit(double distance) {
        double r = distance / 2.0;
        double omega = std::sqrt(m_G / (4.0 * r * r * r));
        m_p1.position = Vector3(-r, 0, 0);
        m_p2.position = Vector3( r, 0, 0);
        m_p1.velocity = Vector3(0, -0.25, 0);
        m_p2.velocity = Vector3(0,  0.25, 0);

        // Проверка начальной энергии
        qDebug() << "Начальная энергия (круговая орбита):" << computeTotalEnergy();
    }

    // Инициализация по Максвеллу
    void initRandomVelocities(double temperature, double distance) {
        // Инициализация начальной позиции
        double r = distance / 2.0;
        m_p1.position = Vector3(-r, 0, 0);
        m_p2.position = Vector3( r, 0, 0);

        // Генератор случайных чисел
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> dist(0.0, std::sqrt(m_G * temperature / m_p1.mass));

        // Генерируем случайные скорости для обеих частиц
        Vector3 v1_random(dist(gen), dist(gen), dist(gen));
        Vector3 v2_random(dist(gen), dist(gen), dist(gen));

        // Вычисляем суммарный импульс
        Vector3 totalMomentum = v1_random * m_p1.mass + v2_random * m_p2.mass;

        // Вычитаем суммарный импульс, чтобы система не двигалась как целое
        Vector3 correction = totalMomentum * (1. / (m_p1.mass + m_p2.mass)); // total / (m1 + m2)
        v1_random = v1_random - correction;
        v2_random = v2_random - correction;

        m_p1.velocity = v1_random;
        m_p2.velocity = v2_random;

        qDebug() << "Случайные скорости заданы для температуры:" << temperature;
        qDebug() << "v1:" << v1_random.x << v1_random.y << v1_random.z;
        qDebug() << "v2:" << v2_random.x << v2_random.y << v2_random.z;

        // Проверка начальной энергии
        qDebug() << "Начальная энергия (Случайная орбита):" << computeTotalEnergy();
    }

    // Инициализация с нулевыми скоростями
    void initZeroVelocities(double distance) {
        // Инициализация начальной позиции
        double r = distance / 2.0;
        m_p1.position = Vector3(-r, 0, 0);
        m_p2.position = Vector3( r, 0, 0);

        m_p1.velocity = Vector3(0, 0, 0);
        m_p2.velocity = Vector3(0, 0, 0);

        // Проверка начальной энергии
        qDebug() << "Начальная энергия (Нулевая орбита):" << computeTotalEnergy();
    }

    // Решение методом Верлета
    Result solveVerlet(int numSteps) {
        Result result;
        saveState(result, 0);
        for (int step = 0; step < numSteps; ++step) {
            verletStep();
            saveState(result, (step + 1) * m_dt);
        }
        return result;
    }

    // Решение методом РКН4
    Result solveRKN4(int numSteps) {
        Result result;
        saveState(result, 0);
        for (int step = 0; step < numSteps; ++step) {
            rkn4Step();
            saveState(result, (step + 1) * m_dt);
        }
        return result;
    }

    double computeTotalEnergy() const {
        double ke = 0.5 * m_p1.mass * m_p1.velocity.lengthSq() +
                    0.5 * m_p2.mass * m_p2.velocity.lengthSq();
        double r = (m_p2.position - m_p1.position).length();
        double pe = -m_G * m_p1.mass * m_p2.mass / r;
        return ke + pe;
    }

private:
    double m_dt;
    double m_G;
    Particle m_p1, m_p2;

    std::pair<Vector3, Vector3> computeAccelerations(const Vector3& r1, const Vector3& r2) const {
        Vector3 dr = r2 - r1;
        double r = dr.length();
        if (r < 1e-10) return {Vector3(0,0,0), Vector3(0,0,0)};
        double r3 = r * r * r;
        Vector3 a1 = dr * (m_G * m_p2.mass / r3);
        Vector3 a2 = dr * (-m_G * m_p1.mass / r3);
        return {a1, a2};
    }

    // Шаг скоростного Верлета
    void verletStep() {
        auto [a1, a2] = computeAccelerations(m_p1.position, m_p2.position);
        Vector3 newPos1 = m_p1.position + m_p1.velocity * m_dt + a1 * (0.5 * m_dt * m_dt);
        Vector3 newPos2 = m_p2.position + m_p2.velocity * m_dt + a2 * (0.5 * m_dt * m_dt);
        auto [newA1, newA2] = computeAccelerations(newPos1, newPos2);
        m_p1.velocity += (a1 + newA1) * (0.5 * m_dt);
        m_p2.velocity += (a2 + newA2) * (0.5 * m_dt);
        m_p1.position = newPos1;
        m_p2.position = newPos2;
    }

    // Шаг РКН4
    void rkn4Step() {
        const double sqrt3 = std::sqrt(3.0);
        const double alpha1 = (3.0 - sqrt3) / 6.0;
        const double alpha2 = (3.0 + sqrt3) / 6.0;
        const double alpha3 = alpha1;  // alpha3 = alpha1

        const double gamma1 = (3.0 - 2.0 * sqrt3) / 12.0;
        const double gamma2 = 0.5;
        const double gamma3 = gamma1;  // gamma3 = gamma1

        Vector3 r1_temp, r2_temp;
        std::pair<Vector3, Vector3> k1, k2, k3;

        // Сохраняем состояние
        Vector3 r1 = m_p1.position;
        Vector3 r2 = m_p2.position;
        Vector3 v1 = m_p1.velocity;
        Vector3 v2 = m_p2.velocity;

        // Этап 1: r^1 = x^n + Δt * α1 * v^n
        r1_temp = r1 + v1 * (m_dt * alpha1);
        r2_temp = r2 + v2 * (m_dt * alpha1);
        k1 = computeAccelerations(r1_temp, r2_temp);

        // Этап 2: r^2 = x^n + Δt * α2 * v^n + Δt^2 * γ1 * (α2 - α1) * φ1
        r1_temp = r1 + v1 * (m_dt * alpha2) +
                  k1.first * (m_dt * m_dt * gamma1 * (alpha2 - alpha1));
        r2_temp = r2 + v2 * (m_dt * alpha2) +
                  k1.second * (m_dt * m_dt * gamma1 * (alpha2 - alpha1));
        k2 = computeAccelerations(r1_temp, r2_temp);

        // Этап 3: r^3 = x^n + Δt * α3 * v^n + Δt^2 * γ1 * (α3 - α2) * φ1 + Δt^2 * γ2 * (α3 - α1) * φ2
        r1_temp = r1 + v1 * (m_dt * alpha3) +
                  k1.first * (m_dt * m_dt * gamma1 * (alpha3 - alpha2)) +
                  k2.first * (m_dt * m_dt * gamma2 * (alpha3 - alpha1));
        r2_temp = r2 + v2 * (m_dt * alpha3) +
                  k1.second * (m_dt * m_dt * gamma1 * (alpha3 - alpha2)) +
                  k2.second * (m_dt * m_dt * gamma2 * (alpha3 - alpha1));
        k3 = computeAccelerations(r1_temp, r2_temp);

        // Обновление позиций:
        // r^{n+1} = x^n + Δt * v^n + Δt^2 * [γ1*(1-α1)*φ1 + γ2*(1-α2)*φ2 + γ3*(1-α3)*φ3]
        m_p1.position = r1 + v1 * m_dt +
            k1.first * (m_dt * m_dt * gamma1 * (1.0 - alpha1)) +
            k2.first * (m_dt * m_dt * gamma2 * (1.0 - alpha2)) +
            k3.first * (m_dt * m_dt * gamma3 * (1.0 - alpha3));

        m_p2.position = r2 + v2 * m_dt +
            k1.second * (m_dt * m_dt * gamma1 * (1.0 - alpha1)) +
            k2.second * (m_dt * m_dt * gamma2 * (1.0 - alpha2)) +
            k3.second * (m_dt * m_dt * gamma3 * (1.0 - alpha3));

        // Обновление скоростей:
        // v^{n+1} = v^n + Δt * (γ1*φ1 + γ2*φ2 + γ3*φ3)
        m_p1.velocity = v1 + (k1.first * gamma1 + k2.first * gamma2 + k3.first * gamma3) * m_dt;
        m_p2.velocity = v2 + (k1.second * gamma1 + k2.second * gamma2 + k3.second * gamma3) * m_dt;
    }

    void saveState(Result& result, double time) {
        result.time.push_back(time);
        result.energy.push_back(computeTotalEnergy());
        result.pos1.push_back(m_p1.position);
        result.pos2.push_back(m_p2.position);
        result.vel1.push_back(m_p1.velocity);
        result.vel2.push_back(m_p2.velocity);
    }
};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Начальные данные
    double m_time = 10;
    int m_numSteps = 1000;
    double m_dt = m_time / m_numSteps;
    double m_distance = 1.0;
    double m_grav = 1.0;

    // Результаты
    Result *verletres;
    Result *rkn4res;

    // Виджеты для графиков
    QCustomPlot *m_rkn4Plot;
    QCustomPlot *m_rkn4_devPlot;
    QCustomPlot *m_verletPlot;
    QCustomPlot *m_verlet_devPlot;
    QCustomPlot *m_pos1Plot;
    QCustomPlot *m_pos2Plot;

    // Методы для построения графиков
    void setupCustomPlot();
    void updatePlot();

private slots:
    void on_time_edit_editingFinished();

    void on_grav_edit_editingFinished();

    void on_distance_edit_editingFinished();

    void on_steps_edit_editingFinished();

    void on_compute_button_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
