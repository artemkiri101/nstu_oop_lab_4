#include "PrimaryDistribution.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <gsl/gsl_sf_bessel.h>
#include <limits>

using namespace std;

#define M_PI 3.14159265358979323846

// Вспомогательная функция для функции Бесселя
double bessel_k(double nu, double x) {
    return gsl_sf_bessel_Knu(nu, x);
}

// Конструктор с параметрами
PrimaryDistribution::PrimaryDistribution(double mu, double lambda, double v) 
    : mu(mu), lambda(lambda), v(v) {
    if (lambda <= 0) {
        throw invalid_argument("Параметр масштаба lambda должен быть положительным. Получено: " + to_string(lambda));
    }
    if (v <= 0) {
        throw invalid_argument("Параметр формы v должен быть положительным. Получено: " + to_string(v));
    }
    if (isnan(mu) || isnan(lambda) || isnan(v)) {
        throw invalid_argument("Параметры не могут быть NaN");
    }
    if (isinf(mu) || isinf(lambda) || isinf(v)) {
        throw invalid_argument("Параметры не могут быть бесконечными");
    }
}

// Конструктор из потока
PrimaryDistribution::PrimaryDistribution(istream& in) {
    load(in);
}

// Геттеры
double PrimaryDistribution::getMu() const { 
    return mu; 
}

double PrimaryDistribution::getLambda() const { 
    return lambda; 
}

double PrimaryDistribution::getV() const { 
    return v; 
}

// Сеттеры с проверкой корректности
void PrimaryDistribution::setMu(double newMu) {
    if (isnan(newMu)) {
        throw invalid_argument("mu не может быть NaN");
    }
    mu = newMu;
}

void PrimaryDistribution::setLambda(double newLambda) {
    if (newLambda <= 0) {
        throw invalid_argument("Параметр масштаба lambda должен быть положительным. Получено: " + to_string(newLambda));
    }
    if (isnan(newLambda)) {
        throw invalid_argument("lambda не может быть NaN");
    }
    lambda = newLambda;
}

void PrimaryDistribution::setV(double newV) {
    if (newV <= 0) {
        throw invalid_argument("Параметр формы v должен быть положительным. Получено: " + to_string(newV));
    }
    if (isnan(newV)) {
        throw invalid_argument("v не может быть NaN");
    }
    v = newV;
}

void PrimaryDistribution::setParameters(double newMu, double newLambda, double newV) {
    if (newLambda <= 0 || newV <= 0) {
        throw invalid_argument("lambda и v должны быть положительными");
    }
    if (isnan(newMu) || isnan(newLambda) || isnan(newV)) {
        throw invalid_argument("Параметры не могут быть NaN");
    }
    mu = newMu;
    lambda = newLambda;
    v = newV;
}

// Статические вспомогательные методы
double PrimaryDistribution::uniformRandom() {
    return static_cast<double>(rand()) / RAND_MAX;
}

double PrimaryDistribution::normalRandom() {
    double u1 = uniformRandom();
    double u2 = uniformRandom();
    
    // Гарантируем, что u1 не равно 0
    while (u1 <= 1e-10) {
        u1 = uniformRandom();
    }
    
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}

// Реализация интерфейса IDistribution: вычисление плотности
double PrimaryDistribution::pdf(double x) const {
    if (lambda <= 0 || v <= 0) {
        throw runtime_error("Объект распределения в некорректном состоянии");
    }
    
    double k1 = bessel_k(1.0, v);
    if (k1 <= 0 || isnan(k1) || isinf(k1)) {
        return 0.0;
    }
    
    // Стандартизация x
    double x_standard = (x - mu) / lambda;
    
    // Вычисление плотности по формуле (1.2)
    double z = 1.0 / (2.0 * sqrt(v) * k1);
    double exp_arg = -v * sqrt(1.0 + (x_standard * x_standard) / v);
    
    return (1.0 / lambda) * z * exp(exp_arg);
}

// Реализация интерфейса IDistribution: вычисление моментов
void PrimaryDistribution::moments(double* mean, double* variance, 
                                 double* skewness, double* kurtosis) const {
    if (lambda <= 0 || v <= 0) {
        throw runtime_error("Объект распределения в некорректном состоянии");
    }
    
    // Математическое ожидание равно mu (формула 1.3)
    if (mean) {
        *mean = mu;
    }
    
    // Асимметрия всегда равна 0 для симметричного распределения
    if (skewness) {
        *skewness = 0.0;
    }
    
    // Вычисление функций Бесселя
    double k1 = bessel_k(1.0, v);
    double k2 = bessel_k(2.0, v);
    double k3 = bessel_k(3.0, v);
    
    if (isnan(k1) || isinf(k1) || k1 <= 0) {
        throw runtime_error("Ошибка вычисления функции Бесселя K1(v)");
    }
    
    // Дисперсия: Dξ = λ² * (K₂(v) / K₁(v)) (формула 1.4)
    if (variance) {
        *variance = lambda * lambda * (k2 / k1);
        if (isnan(*variance) || isinf(*variance)) {
            throw runtime_error("Ошибка вычисления дисперсии");
        }
    }
    
    // Эксцесс: γ₂ = 3 * K₃(v) * K₁(v) / (K₂(v)²) - 3 (формула 1.5)
    if (kurtosis && k2 > 0) {
        *kurtosis = 3.0 * k3 * k1 / (k2 * k2) - 3.0;
        if (isnan(*kurtosis) || isinf(*kurtosis)) {
            throw runtime_error("Ошибка вычисления эксцесса");
        }
    }
}

// Реализация интерфейса IDistribution: генерация случайной величины
double PrimaryDistribution::generate() const {
    if (lambda <= 0 || v <= 0) {
        return 0.0;
    }
    
    // Реализация алгоритма генерации по формуле (1.6)
    double delta = (2.0 / v) * (sqrt(1.0 + v * v) - 1.0);
    double t;
    int attempts = 0;
    const int max_attempts = 1000;
    
    while (attempts < max_attempts) {
        attempts++;
        
        // Генерируем две равномерные случайные величины
        double r1 = uniformRandom();
        double r2 = uniformRandom();
        
        // Гарантируем, что они не равны 0
        while (r1 <= 1e-12) r1 = uniformRandom();
        while (r2 <= 1e-12) r2 = uniformRandom();
        
        // Вычисляем t
        t = -2.0 / delta * log(r1);
        
        if (t <= 1e-12) continue;
        
        // Проверяем условие принятия
        double left_side = -log(r2);
        double term1 = (v - delta) * t / 2.0;
        double term2 = v / (2.0 * t);
        double term3 = sqrt(v * (v - delta));
        double right_side = term1 + term2 - term3;
        
        if (left_side <= right_side) {
            continue;
        }
        
        // Условие выполнено
        break;
    }
    
    // Если превышено максимальное количество попыток, используем нормальное распределение
    if (attempts >= max_attempts) {
        return mu + lambda * normalRandom();
    }
    
    // Генерируем нормальную случайную величину
    double z = normalRandom();
    double x_standard = z * sqrt(t);
    
    // Применяем сдвиг и масштаб
    return mu + lambda * x_standard;
}

// Реализация интерфейса IDistribution: вывод информации
void PrimaryDistribution::printInfo(ostream& out) const {
    out << "  Основное распределение (СГР):\n";
    out << "    μ (сдвиг) = " << mu << "\n";
    out << "    λ (масштаб) = " << lambda << "\n";
    out << "    ν (форма) = " << v << "\n";
    
    try {
        double mean, variance, skewness, kurtosis;
        moments(&mean, &variance, &skewness, &kurtosis);
        
        out << "    Математическое ожидание: " << mean << "\n";
        out << "    Дисперсия: " << variance << "\n";
        out << "    Коэффициент асимметрии: " << skewness << "\n";
        out << "    Коэффициент эксцесса: " << kurtosis << "\n";
        
        // Тестовые значения плотности
        out << "    Плотность f(0): " << pdf(0.0) << "\n";
        out << "    Плотность f(1): " << pdf(1.0) << "\n";
        out << "    Плотность f(2): " << pdf(2.0) << "\n";
        
    } catch (const exception& e) {
        out << "    Ошибка вычисления моментов: " << e.what() << "\n";
    }
}

// Реализация интерфейса IPersistent: сохранение
void PrimaryDistribution::save(ostream& out) const {
    if (!out) {
        throw runtime_error("Ошибка записи в поток");
    }
    
    out << mu << " " << lambda << " " << v;
    
    if (out.fail()) {
        throw runtime_error("Ошибка записи параметров в поток");
    }
}

// Реализация интерфейса IPersistent: загрузка
void PrimaryDistribution::load(istream& in) {
    if (!in) {
        throw runtime_error("Ошибка чтения из потока");
    }
    
    double newMu, newLambda, newV;
    in >> newMu >> newLambda >> newV;
    
    if (in.fail()) {
        throw runtime_error("Ошибка чтения параметров из потока");
    }
    
    // Устанавливаем параметры с проверкой
    setParameters(newMu, newLambda, newV);
}

// Реализация интерфейса IPersistent: проверка состояния
bool PrimaryDistribution::isValid() const {
    return (lambda > 0) && (v > 0) && 
           !isnan(mu) && !isnan(lambda) && !isnan(v) &&
           !isinf(mu) && !isinf(lambda) && !isinf(v);
}

// Вспомогательные функции для совместимости с distributions.c
extern "C" {
    double pdf_main(double x, double mu, double lambda, double v) {
        try {
            PrimaryDistribution dist(mu, lambda, v);
            return dist.pdf(x);
        } catch (...) {
            return 0.0;
        }
    }
    
    void moments_main(double mu, double lambda, double v, 
                     double *mean, double *variance, 
                     double *skewness, double *kurtosis) {
        try {
            PrimaryDistribution dist(mu, lambda, v);
            dist.moments(mean, variance, skewness, kurtosis);
        } catch (...) {
            if (mean) *mean = 0;
            if (variance) *variance = 0;
            if (skewness) *skewness = 0;
            if (kurtosis) *kurtosis = 0;
        }
    }
    
    double generate_main(double mu, double lambda, double v) {
        try {
            PrimaryDistribution dist(mu, lambda, v);
            return dist.generate();
        } catch (...) {
            return 0.0;
        }
    }
}